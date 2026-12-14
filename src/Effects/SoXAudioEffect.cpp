/**
 * @file
 * The <C>SoXAudioEffect</C> body implements the root class for
 * all SoX audio effects.
 *
 * @author Dr. Thomas Tensi
 * @date   2020-08
 */

/*=========*/
/* IMPORTS */
/*=========*/

#include "SoXAudioEffect.h"
#include "Logging.h"

/*--------------------*/

using SoXPlugins::Effects::SoXAudioEffect;

/** abbreviation for StringUtil */
using STR = BaseModules::StringUtil;

/*====================*/

static const String _undefinedString = "???";

/** the data point rate used for initialization */
static const Real _undefinedDataPointRate = 100.0;

/** time position used for initialization */
static const Real _undefinedTimePosition = -999999.99;

/*--------------------*/
/* setup              */
/*--------------------*/

SoXAudioEffect::SoXAudioEffect ()
     : _valueChangeObserver{nullptr},
       _dataPointRate{_undefinedDataPointRate},
       _channelCount{0},
       _effectParameterMap{},
       _currentTimePosition{_undefinedTimePosition},
       _deltaTime{_undefinedTimePosition},
       _expectedNextTimePosition{_undefinedTimePosition},
       _timePositionHasMoved{true},
       _parametersAreValid{false},
       _mutex{},
       _effectDescriptor{}
{
    Logging_trace(">>");
    Logging_trace("<<");
}

/*--------------------*/

SoXAudioEffect::~SoXAudioEffect ()
{
    Logging_trace(">>");
    _effectDescriptor = nullptr;
    Logging_trace("<<");
}

/*-----------------------*/
/* string representation */
/*-----------------------*/

String SoXAudioEffect::toString () const
{
    String effectName = name();
    STR::replace(effectName, " ", "");
    String className = (effectName == _undefinedString
                        ? "SoX"
                        : effectName + "_");
    className += "AudioEffect";
    String st;
    st += className + "(";
    st += "_dataPointRate = " + TOSTRING(_dataPointRate) + "Hz";
    st += ", _channelCount = " + TOSTRING(_channelCount);
    st += (", _currentTimePosition = "
           + TOSTRING(_currentTimePosition) + "s");
    st += (", _deltaTime = " + TOSTRING(_deltaTime) + "s");
    st += (", _expectedNextTimePosition = "
           + TOSTRING(_expectedNextTimePosition) + "s");
    st += (", _timePositionHasMoved = "
           + TOSTRING(_timePositionHasMoved));
    st += ", _parametersAreValid = " + TOSTRING(_parametersAreValid);
    st += ", _effectParameterMap = " +  _effectParameterMap.toString();
    st += ", _effectDescriptor = " + _effectDescriptorToString();
    st += ")";

    return st;
}

/*--------------------*/

String SoXAudioEffect::_effectDescriptorToString () const
{
    return (_effectDescriptor == nullptr
            ? "nullptr"
            : "_EffectDescriptor()");
}

/*--------------------*/

String SoXAudioEffect::_internalState () const
{
    return "";
}

/*--------------------*/
/* property queries   */
/*--------------------*/

Natural SoXAudioEffect::channelCount () const
{
    return _channelCount;
}

/*--------------------*/

Real SoXAudioEffect::dataPointRate () const
{
    return _dataPointRate;
}

/*--------------------*/

Boolean SoXAudioEffect::isTimeVariant () const
{
    return false;
}

/*--------------------*/

Boolean SoXAudioEffect::hasValidParameters () const
{
    Logging_trace(">>");
    const Boolean result = _parametersAreValid;
    Logging_trace1("<<: %1", TOSTRING(result));
    return result;
}

/*--------------------*/

String SoXAudioEffect::name () const
{
    return _undefinedString;
}

/*--------------------*/

Real SoXAudioEffect::tailLength () const
{
    return 0.0;
}

/*--------------------*/
/* parameter map      */
/*--------------------*/

SoXEffectParameterMap& SoXAudioEffect::effectParameterMap () const
{
    return (SoXEffectParameterMap &) _effectParameterMap;
}

/*--------------------*/

void SoXAudioEffect::setParameterValidity (IN Boolean isValid)
{
    Logging_trace1(">>: %1", TOSTRING(isValid));
    _parametersAreValid = isValid;
    Logging_trace("<<");
}

/*--------------------*/

void SoXAudioEffect::setValue (IN String& parameterName,
                               IN String& value)
{
    Logging_trace2(">>: parameterName = %1, value = %2",
                   parameterName, value);

    Dictionary dictionary;
    dictionary.set(parameterName, value);
    setValues(dictionary);

    Logging_trace("<<");
}

/*--------------------*/

void SoXAudioEffect::setValues (IN Dictionary& dictionary,
                                IN Boolean lockIsUsed)
{
    Logging_trace1(">>: %1", dictionary.toString());
    
    Dictionary changedValueDictionary;
    SoXValueChangeKind valueChangeKind =
        SoXValueChangeKind::noChange;

    for (const auto& [parameterName, value] : dictionary) {
        if (!_effectParameterMap.valueIsDifferent(parameterName, value)) {
            /* break cycles: if value is already known, ignore change */
        } else if (!_effectParameterMap
                   .isAllowedValue(parameterName, value)) {
            /* do not store a bad value */
        } else {
            changedValueDictionary.set(parameterName, value);
            _mutex.conditional_lock(lockIsUsed);
            _effectParameterMap.setValue(parameterName, value);
            SoXValueChangeKind localValueChangeKind =
                _setValueInternal(parameterName, value);
            _mutex.conditional_unlock(lockIsUsed);
            valueChangeKind =
                std::max(localValueChangeKind, valueChangeKind);
        }
    }

    if (lockIsUsed) {
        /* only inform observers when this is a call from outside */
        _valueChangeObserver.notifyAboutValueChange(changedValueDictionary,
                                                    valueChangeKind);
    }

    Logging_trace("<<");
}

/*----------------------*/
/* data change listener */
/*----------------------*/

void SoXAudioEffect::
setValueChangeHandler (Object valueChangeHandler,
                       SoXValueChangeNotification notificationProc)
{
    Logging_trace(">>");
    _valueChangeObserver.set(valueChangeHandler, notificationProc);
    Logging_trace("<<");
}

/*--------------------*/
/* event handling     */
/*--------------------*/

void SoXAudioEffect::_handleDataPointRateChange (IN Real dataPointRate)
{
    Logging_trace1(">>: dataPointRate = %1", TOSTRING(dataPointRate));
    Logging_trace("<<");
}

/*--------------------*/

void SoXAudioEffect::prepareToPlay (IN Real dataPointRate)
{
    Logging_trace1(">>: dataPointRate = %1", TOSTRING(dataPointRate));

    _deltaTime                = Real::one / dataPointRate;
    _expectedNextTimePosition = Real::infinity;

    if (dataPointRate == _dataPointRate) {
        Logging_trace("--: no recalculation");
    } else {
        _dataPointRate = dataPointRate;
        _handleDataPointRateChange(dataPointRate);
    }
    
    Logging_trace("<<");
}

/*--------------------*/

void SoXAudioEffect::processBlock (IN Real timePosition,
                                   INOUT AudioDataPointListVector& buffer)
{
    Logging_trace1(">>: timePosition = %1", TOSTRING(timePosition));

    const Real maximumAcceptableTimeDifference = 1E-3;
    const Natural newChannelCount = buffer.size();
    const Boolean channelCountHasChanged =
        _channelCount != newChannelCount;

    _currentTimePosition = timePosition;
    _channelCount        = newChannelCount;

    /* check whether timing has changed significantly */
    const Real absoluteDifference =
        Real::abs(_currentTimePosition - _expectedNextTimePosition);
    _timePositionHasMoved =
        (absoluteDifference > maximumAcceptableTimeDifference);

    if (_timePositionHasMoved && isTimeVariant()
        || channelCountHasChanged) {
        /* channel count has changed or playhead was moved ==> keep
           time synchronisation of modulation waveforms */
        recalculate();
    }

    if (_channelCount > 0) {
        const Natural dataPointCount = buffer[0].size();
        _expectedNextTimePosition = (timePosition
                                     + Real(dataPointCount) * _deltaTime);
    }

    if (_parametersAreValid) {
        Real effectiveTime = timePosition;
        const Natural dataPointCount = buffer[0].size();
        AudioDataPointList inputDataPointList{_channelCount};
        AudioDataPointList outputDataPointList{_channelCount};

        /* go through all frames */
        for (Natural i = 0;  i < dataPointCount;  i++) {
            String st;
            buffer.getFrame(inputDataPointList, i);

            if (Logging_isActive) {
                st = STR::expand("time = %1ms, inputDataPoints = %2",
                                 TOSTRING(effectiveTime * 1000.0),
                                 inputDataPointList.toString(false));
                String internalState = _internalState();

                if (internalState > "") {
                    st += ", " + internalState;
                }
            }

            if (!_mutex.try_lock()) {
                /* when the parameters are changed set the output to
                   zero */
                outputDataPointList.setToZero();
            } else {
                _applyForFrame(inputDataPointList, outputDataPointList);
                _mutex.unlock();
            }

            Logging_trace2("--: %1, outputDataPoints = %2",
                           st, outputDataPointList.toString(false));
            buffer.setFrame(outputDataPointList, i);
            effectiveTime += _deltaTime;
        }
    }

    Logging_trace("<<");
}

/*--------------------*/

void SoXAudioEffect::recalculate ()
{
    Logging_trace(">>");
    Logging_trace("<<");
}

/*--------------------*/

void SoXAudioEffect::releaseResources ()
{
    Logging_trace(">>");
    _expectedNextTimePosition = Real::infinity;
    Logging_trace("<<");
}

