#########################################
# CMAKE file for the SoXPlugins project #
#                                       #
# Dr. Thomas Tensi, 2022-09             #
#########################################

CMAKE_MINIMUM_REQUIRED(VERSION 3.20...4.4)

SET(CMAKE_OSX_DEPLOYMENT_TARGET "12.3" CACHE STRING "" FORCE)

PROJECT(SoXPlugins
        VERSION 1.0
        LANGUAGES C CXX)

# =============================
# === program configuration ===
# =============================

INCLUDE(_UtilityFunctions.cmake)
INCLUDE(_GlobalConfiguration.cmake)
INCLUDE(_GlobalConfiguration_Plugin.cmake)

# --- compiler ---
INCLUDE(_CompilerConfiguration.cmake)
INCLUDE(_CompilerConfiguration_Plugin.cmake)
CMPCONF_initialize()

# --- LaTeX ---
FIND_PACKAGE(LATEX QUIET OPTIONAL_COMPONENTS PDFLATEX)

# --- DoxyGen ---
FIND_PACKAGE(Doxygen QUIET)

# --- JUCE ---
FIND_PACKAGE(juce QUIET)

# local configuration settings
INCLUDE(_LocalConfiguration.cmake)

# define whether programs are strictly compatible to SoX_ng
SET(isStrictlyCompatibleToSoX TRUE)

# ===========================

# list of all plugin names available as plugins
SET(shortPluginNameList
    ChorusAndEcho Compander Filter FlangerPhaserAndTremolo Gain
    Overdrive Reverb)

# the list of supported plugin formats
SET(pluginFormatList "VST3" "LV2" "AU")
# SET(pluginFormatList "VST3" "AU")
# SET(pluginFormatList "LV2")

# a command line test program for optimization
SET(testProgramName "ZZZ_Test-SoXPlugins")

# architectures used when building for MacOS (universal build)
SET(architecturesForMacOS "arm64" "x86_64")

# the plugin suite version
SET(pluginVersion       0.98.2)
SET(pluginVersionNumber 0x009802)

# ===================
# === directories ===
# ===================

# --- source directories ---
CMAKE_PATH(SET srcDirectory NORMALIZE
           ${CMAKE_CURRENT_SOURCE_DIR}/../src)
CMAKE_PATH(SET srcAudioSupportDirectory NORMALIZE
           ${srcDirectory}/Audio)
CMAKE_PATH(SET srcBaseModulesDirectory NORMALIZE
           ${srcDirectory}/BaseModules)
CMAKE_PATH(SET srcBaseTypesDirectory NORMALIZE
           ${srcDirectory}/BaseTypes)
CMAKE_PATH(SET srcHelpersDirectory NORMALIZE
           ${srcDirectory}/Helpers)
CMAKE_PATH(SET srcContainersDirectory NORMALIZE
           ${srcBaseTypesDirectory}/Containers)
CMAKE_PATH(SET srcGenericTypesDirectory NORMALIZE
           ${srcBaseTypesDirectory}/GenericTypes)
CMAKE_PATH(SET srcPrimitivesDirectory NORMALIZE
           ${srcBaseTypesDirectory}/Primitives)
CMAKE_PATH(SET srcJuceFacadeDirectory NORMALIZE
           ${srcDirectory}/Libraries/JuceFacade)
CMAKE_PATH(SET srcStdCFacadeDirectory NORMALIZE
           ${srcDirectory}/Libraries/StandardCFacade)
CMAKE_PATH(SET srcViewAndControllerDirectory NORMALIZE
           ${srcDirectory}/ViewAndController)
CMAKE_PATH(SET srcEffectsDirectory NORMALIZE
           ${srcDirectory}/Effects)
CMAKE_PATH(SET srcEffectsTestDirectory NORMALIZE
           ${srcEffectsDirectory}/SoX-Test)
CMAKE_PATH(SET srcSupportToolsDirectory NORMALIZE
           ${CMAKE_CURRENT_SOURCE_DIR}/SupportTools)

FOREACH(shortPluginName ${shortPluginNameList})
    SET(pluginName SoX${shortPluginName})
    CMAKE_PATH(SET srcEffect${shortPluginName}Directory NORMALIZE
               ${srcEffectsDirectory}/${pluginName})
ENDFOREACH(shortPluginName)

CMAKE_PATH(SET testFileDirectory NORMALIZE
           ${CMAKE_CURRENT_SOURCE_DIR}/../test)

# --- include directories ---

SET(standardIncludeDirectoryList
    ${srcAudioSupportDirectory}
    ${srcBaseModulesDirectory}
    ${srcContainersDirectory}
    ${srcGenericTypesDirectory}
    ${srcPrimitivesDirectory}
    ${srcEffectsDirectory}
    ${srcStdCFacadeDirectory}
    ${srcHelpersDirectory}
)

SET(pluginRelatedIncludeDirectoryList
    ${srcJuceFacadeDirectory}
    ${srcViewAndControllerDirectory}
)

GLOBP_appendJuceIncludeDirectories(pluginRelatedIncludeDirectoryList
                                   "${JUCE_DIR}")

# --- add include directories and libraries for Unix ---
IF(LINUX)
    FIND_PACKAGE(PkgConfig REQUIRED) 
    SET(relevantPackageList freetype2)
    PKG_CHECK_MODULES(linuxPackages ${relevantPackageList})
    SET(unixIncludeDirectoryList /usr/include/freetype2)
    SET(unixLibraryList ${linuxPackages_LINK_LIBRARIES})

    LIST(APPEND pluginRelatedIncludeDirectoryList
         ${unixIncludeDirectoryList}
    )
ENDIF(LINUX)

# --- Windows specific files ---
IF(MSVC)
    CMAKE_PATH(SET debuggerVisualizationFileDirectory
               ${CMAKE_CURRENT_SOURCE_DIR}/Windows)
    SET(debuggerVisualizationFileNameList
        ${debuggerVisualizationFileDirectory}/audio.natvis
        ${debuggerVisualizationFileDirectory}/basemodules.natvis
        ${debuggerVisualizationFileDirectory}/basetypes.natvis)
ELSE()
    SET(debuggerVisualizationFileNameList )
ENDIF()

# ====================
# === source files ===
# ====================

SET(srcCommonAudioFileList
    ${srcAudioSupportDirectory}/AudioDataPoint.cpp
    ${srcAudioSupportDirectory}/AudioDataPointList.cpp
    ${srcAudioSupportDirectory}/AudioDataPointListVector.cpp
    ${srcAudioSupportDirectory}/AudioDataPointRingBuffer.cpp
    ${srcAudioSupportDirectory}/AudioDataPointRingBufferVector.cpp
    ${srcAudioSupportDirectory}/DelayLine.cpp
    ${srcAudioSupportDirectory}/DelayLineList.cpp
    ${srcAudioSupportDirectory}/IIRFilter.cpp
    ${srcAudioSupportDirectory}/WaveForm.cpp
)

SET(srcBaseModulesFileList
    ${srcBaseModulesDirectory}/Configuration.cpp
    ${srcBaseModulesDirectory}/File.cpp
    ${srcBaseModulesDirectory}/LoggingSupport.cpp
    ${srcBaseModulesDirectory}/OperatingSystem.cpp
    ${srcBaseModulesDirectory}/StringUtil.cpp
)

SET(srcContainersFileList
    ${srcContainersDirectory}/ByteList.cpp
    ${srcContainersDirectory}/Dictionary.cpp
    ${srcContainersDirectory}/IntegerList.cpp
    ${srcContainersDirectory}/NaturalList.cpp
    ${srcContainersDirectory}/RealList.cpp
    ${srcContainersDirectory}/StringList.cpp
    ${srcContainersDirectory}/StringSet.cpp
)

SET(srcEffectsBaseFileList
    ${srcEffectsDirectory}/SoXAudioEffect.cpp
)

SET(srcGenericTypesFileList
    ${srcGenericTypesDirectory}/GenericListInterpolator.cpp
)

SET(srcHelpersFileList
    ${srcHelpersDirectory}/SoXEffectParameterMap.cpp
    ${srcHelpersDirectory}/SoXValueChangeObserver.cpp
)

SET(srcPrimitivesFileList
    ${srcPrimitivesDirectory}/MyString.cpp
    ${srcPrimitivesDirectory}/Real.cpp
    ${srcPrimitivesDirectory}/TimeAndDuration.cpp
)

SET(srcViewAndControllerFileList
    ${srcViewAndControllerDirectory}/SoXAudioEditor.cpp
    ${srcViewAndControllerDirectory}/SoXAudioEditorWidget.cpp
    ${srcViewAndControllerDirectory}/SoXAudioProcessor.cpp
)

SET(allSrcFileList
    ${srcBaseModulesFileList}   ${srcCommonAudioFileList}
    ${srcContainersFileList}    ${srcEffectsBaseFileList}
    ${srcGenericTypesFileList}  ${srcHelpersFileList}
    ${srcPrimitivesFileList}    ${srcViewAndControllerFiles}
)

# -------------------------------------------------------------------
# --- constXXXFileListSTD is the file name list for the plain     ---
# --- audio plugin library of some SoX effect                     ---
# -------------------------------------------------------------------

SET(complexPluginsList Compander Reverb)

FOREACH(shortPluginName ${shortPluginNameList})
    SET(pluginName SoX${shortPluginName})
    CMAKE_PATH(SET effectDirectory NORMALIZE
               ${srcEffect${shortPluginName}Directory})
    SET(fileListName srcEffect${shortPluginName}FileListSTD)

    SET(${fileListName}
        ${effectDirectory}/${pluginName}_AudioEffect.cpp)

    IF(shortPluginName IN_LIST complexPluginsList)
        LIST(APPEND ${fileListName}
             ${effectDirectory}/${pluginName}Support.cpp
        )
    ENDIF()

    LIST(APPEND allSrcFileList ${${fileListName}})
ENDFOREACH(shortPluginName)

#---------------------------------------------------------------------
# --- construct XXXFileList_YYY as the file name list for the      ---
# --- library for all effects XXX and plugin formats YYY           ---
# --------------------------------------------------------------------

FOREACH(shortPluginName ${shortPluginNameList})
    SET(pluginName SoX${shortPluginName})
    CMAKE_PATH(SET effectDirectory NORMALIZE
               ${srcEffect${shortPluginName}Directory})

    SET(standardPluginFileList
        ${effectDirectory}/${pluginName}_AudioProcessor.cpp)
    SET(facadeFilePrefix "${srcJuceFacadeDirectory}/JucePlugin")
    
    GLOBP_setupFileNameLists_plugin_ALL(${shortPluginName}
                                        "${pluginFormatList}"
                                        "${standardPluginFileList}"
                                        ${facadeFilePrefix})
ENDFOREACH(shortPluginName)

# -------------------------------------------------------------------
# --- a simple command line test for some of the engines          ---
# -------------------------------------------------------------------

SET(srcEffectsTestFileList
    ${srcEffectsTestDirectory}/SoX-Test_main-std.cpp
)

LIST(APPEND allSrcFileList ${srcEffectsTestFileList})

# --- regression test sources ---
SET(regressionTestFileList
    ${testFileDirectory}/makeTestFiles.${GLOB_batchFileExtension}
)

IF(AU IN_LIST pluginFormatList AND MACOS)
    LIST(APPEND regressionTestFileList
         "${testFileDirectory}/testSoXPlugins-AU.rpp"
    )
ENDIF()

IF(LV2 IN_LIST pluginFormatList)
    LIST(APPEND regressionTestFileList
         "${testFileDirectory}/testSoXPlugins-LV2.rpp"
    )
ENDIF()

IF(VST3 IN_LIST pluginFormatList)
    LIST(APPEND regressionTestFileList
         "${testFileDirectory}/testSoXPlugins-VST3.rpp"
    )
ENDIF()

# #################
# ### FUNCTIONS ###
# #################

FUNCTION(makeSoXViewAndControllerTarget)
    # defines a static library as target <SoXViewAndController> with
    # classes interfacing to JUCE

    SET(targetName SoXViewAndController)
    ADD_LIBRARY(${targetName} STATIC EXCLUDE_FROM_ALL
                ${srcViewAndControllerFileList})
    CMPCONF_addCompilerFlags(${targetName} TRUE)

    TARGET_INCLUDE_DIRECTORIES(${targetName} PUBLIC
                               ${standardIncludeDirectoryList}
                               ${pluginRelatedIncludeDirectoryList})

    SET_TARGET_PROPERTIES(${targetName} PROPERTIES
                          POSITION_INDEPENDENT_CODE TRUE
                          INTERFACE_POSITION_INDEPENDENT_CODE TRUE)
ENDFUNCTION(makeSoXViewAndControllerTarget)

#--------------------

MACRO(pluginMetadataForEffect shortPluginName
      appleSubTypeVariableName lv2PluginClassVariableName
      vst3CategoryVariableName)
    # returns several plugin data variables for given
    # <shortPluginName> in variables with names in
    # <appleSubTypeVariableName>, <lv2PluginClassVariableName> and
    # <vst3CategoryVariableName>: Apple four character AU subtype
    # name, the LV2 plugin class and the vst3 category

    IF(${shortPluginName} STREQUAL "ChorusAndEcho")
        SET(${appleSubTypeVariableName}   "cech")
        SET(${lv2PluginClassVariableName} "DelayPlugin")
        SET(${vst3CategoryVariableName}   "Fx|Delay")
    ELSEIF(${shortPluginName} STREQUAL "Compander")
        SET(${appleSubTypeVariableName}   "mcpd")
        SET(${lv2PluginClassVariableName} "CompressorPlugin")
        SET(${vst3CategoryVariableName}   "Fx|Dynamics")
    ELSEIF(${shortPluginName} STREQUAL "Filter")
        SET(${appleSubTypeVariableName}   "filt")
        SET(${lv2PluginClassVariableName} "FilterPlugin")
        SET(${vst3CategoryVariableName}   "Fx|Filter")
    ELSEIF(${shortPluginName} STREQUAL "FlangerPhaserAndTremolo")
        SET(${appleSubTypeVariableName}   "fptr")
        SET(${lv2PluginClassVariableName} "ModulatorPlugin")
        SET(${vst3CategoryVariableName}   "Fx|Modulation")
    ELSEIF(${shortPluginName} STREQUAL "Gain")
        SET(${appleSubTypeVariableName}   "gain")
        SET(${lv2PluginClassVariableName} "AmplifierPlugin")
        SET(${vst3CategoryVariableName}   "Fx|Tools")
    ELSEIF(${shortPluginName} STREQUAL "Overdrive")
        SET(${appleSubTypeVariableName}   "ovdr")
        SET(${lv2PluginClassVariableName} "DistortionPlugin")
        SET(${vst3CategoryVariableName}   "Fx|Distortion")
    ELSE()
        SET(${appleSubTypeVariableName}   "rvrb")
        SET(${lv2PluginClassVariableName} "ReverbPlugin")
        SET(${vst3CategoryVariableName}   "Fx|Reverb")
    ENDIF()
ENDMACRO(pluginMetadataForEffect)

###########
# TARGETS #
###########

SET(CMAKE_OSX_ARCHITECTURES ${architecturesForMacOS})

# ==================================
# === intermediate library files ===
# ==================================

# --- common services library (primitives containers and common audio) ---
SET(sourceFileList
    ${srcBaseModulesFileList}   ${srcContainersFileList}
    ${srcPrimitivesFileList}    ${srcCommonAudioFileList}
    ${srcEffectsBaseFileList}   ${srcGenericTypesFileList}
    ${srcHelpersFileList}
)

GLOB_makeTarget_commonProjectLibrary("${sourceFileList}"
                                     "${standardIncludeDirectoryList}")

# --- juce library with classes from JUCE ---
CMAKE_PATH(SET jucePrefix NORMALIZE
           ${srcJuceFacadeDirectory}/include_juce)

GLOBP_makeTarget_juceFramework(${jucePrefix}
                               "${pluginRelatedIncludeDirectoryList}")

# --- view and controller library ---
makeSoXViewAndControllerTarget()

ADD_LIBRARY(SupportLibraries INTERFACE)
TARGET_LINK_LIBRARIES(SupportLibraries INTERFACE
                      CommonProjectLibrary JuceFramework SoXViewAndController)

# ================================================
# === support tools e.g. for generating module ===
# === information for VST3 and LV2             ===
# ================================================

SET(supportToolsTargetNamePrefix "PluginSupportTools")

GLOBP_makeTarget_pluginSupportTools(${supportToolsTargetNamePrefix}
                                    "${pluginFormatList}"
                                    ${srcSupportToolsDirectory}
                                    ${JUCE_DIR}
                                    "CommonProjectLibrary")

# ==============================
# === effective target files ===
# ==============================

ADD_CUSTOM_TARGET(SoXPlugins ALL)

# ---------------------------------------------------------
# --- define a target SoX<Effect> combining the plugins ---
# --- for the platform for each effect                  ---
# ---------------------------------------------------------

FOREACH(shortPluginName ${shortPluginNameList})
    SET(pluginName SoX${shortPluginName})
    SET(targetName ${pluginName})
    ADD_CUSTOM_TARGET(${targetName} ALL)
    ADD_DEPENDENCIES(SoXPlugins ${targetName})
    UTIL_Target_setFolder(${targetName} ${pluginName})
ENDFOREACH(shortPluginName)

# ------------------------------------------------------
# - build a static library for each effect without GUI -
# ------------------------------------------------------

ADD_CUSTOM_TARGET(SoXPlugins_Effect ALL)

FOREACH(shortPluginName ${shortPluginNameList})
    SET(pluginName SoX${shortPluginName})
    SET(targetName ${pluginName}_Effect)
    SET(pluginDirectory ${srcEffect${shortPluginName}Directory})
    SET(fileList
        ${srcEffect${shortPluginName}FileListSTD}
        ${debuggerVisualizationFileNameList}
    )
    
    GLOBP_makeTarget_pluginStaticLib(${targetName}
                                     ${pluginDirectory}
                                     "${fileList}")

    IF(${isStrictlyCompatibleToSoX})
        TARGET_COMPILE_DEFINITIONS(${targetName} PUBLIC
                                   "EMULATE_SOX_STRICTLY")
    ENDIF()

    TARGET_LINK_LIBRARIES(${targetName} PUBLIC CommonProjectLibrary)

    UTIL_Target_setFolder(${targetName} ${pluginName})
    ADD_DEPENDENCIES(SoXPlugins_Effect ${targetName})
ENDFOREACH(shortPluginName)

# ---------------------------------------------------------
# --- build a simple program for optimization tests     ---
# ---------------------------------------------------------

SET(targetName ${testProgramName})

SET(testProgramFileList
    ${commonSrcFileList}
    ${srcEffectsDirectory}/SoX-Test/SoX-Test_main-std.cpp
    ${debuggerVisualizationFileNameList}
)

ADD_EXECUTABLE(${targetName} ${testProgramFileList})

CMPCONF_addCompilerFlags(${targetName} TRUE)

TARGET_INCLUDE_DIRECTORIES(${targetName} PUBLIC
                           ${srcEffectsDirectory}/SoXChorusAndEcho
                           ${srcEffectsDirectory}/SoXCompander
                           ${srcEffectsDirectory}/SoXFilter
                           ${srcEffectsDirectory}/SoXFlangerPhaserAndTremolo
                           ${srcEffectsDirectory}/SoXGain
                           ${srcEffectsDirectory}/SoXOverdrive
                           ${srcEffectsDirectory}/SoXReverb)

TARGET_LINK_LIBRARIES(${targetName}
                      CommonProjectLibrary
                      SoXChorusAndEcho_Effect
                      SoXCompander_Effect
                      SoXFilter_Effect
                      SoXFlangerPhaserAndTremolo_Effect
                      SoXGain_Effect
                      SoXOverdrive_Effect
                      SoXReverb_Effect)

# -----------------------------------------------------------------
# --- build a dynamic library for each effect with Juce GUI and ---
# --- format specific client plus the static library of that    ---
# --- SoX effect                                                ---
# -----------------------------------------------------------------

FOREACH(shortPluginName ${shortPluginNameList})
    SET(pluginName     "SoX${shortPluginName}")
    SET(longPluginName "SoX ${shortPluginName}")

    SET(libraryName ${pluginName})
    SET(parentTargetList "${pluginName}")
    SET(includeDirectoryList
        ${standardIncludeDirectoryList}
        ${pluginRelatedIncludeDirectoryList})
    SET(libraryList
        "${pluginName}_Effect"
        SoXViewAndController
        JuceFramework
        CommonProjectLibrary
    )
    SET(definitionList
        JucePlugin_Version=${pluginVersion}
        JucePlugin_VersionCode=${pluginVersionNumber}
        JucePlugin_VersionString="${pluginVersion}"
        JucePlugin_IsMidiEffect=0
        JucePlugin_IsSynth=0
        JucePlugin_ProducesMidiOutput=0
        JucePlugin_WantsMidiInput=0
    )

    # define the specific data for each plugin format
    pluginMetadataForEffect(${shortPluginName}
                            auSubType lv2PluginClass vst3Category)

    GLOBP_collectPluginFormatData(${pluginName} ${longPluginName}
                                  "aufx" 0x61756678 ${auSubType}
                                  "/SoXPlugins" ${lv2PluginClass}
                                  FALSE ${vst3Category})

    GLOBP_makeTarget_plugin("${parentTargetList}"
                            ${supportToolsTargetNamePrefix}
                            ${shortPluginName}
                            ${pluginName}
                            "${pluginFormatList}"
                            "${definitionList}"
                            "${includeDirectoryList}"
                            "${libraryList}"
                            "formatDataList"
    )

    ADD_DEPENDENCIES(SoXPlugins ${pluginName})
ENDFOREACH(shortPluginName)

# ---------------------------
# --- documentation ---
# ---------------------------

GLOB_makeTarget_documentation("documentation" "${allSrcFileList}")

# ====================
# === INSTALLATION ===
# ====================

IF(CMPCONF_compilerIsMSVC)
    # make installation part of build in MSVC
    SET(CMAKE_VS_INCLUDE_INSTALL_TO_DEFAULT_BUILD 1)
ENDIF()

# --- install the documentation ---
GLOB_install_documentationPDF()

# --- install the regression test files ---
GLOB_install_testFiles("${regressionTestFileList}")

# --- install the VST3 and AU plugins to platform directory ---
FOREACH(shortPluginName ${shortPluginNameList})
    SET(pluginName SoX${shortPluginName})

    GLOBP_install_plugin_ALL(${pluginName}
                             "${pluginFormatList}"
                             "")
ENDFOREACH(shortPluginName)
