#
# Generated Makefile - do not edit!
#
# Edit the Makefile in the project folder instead (../Makefile). Each target
# has a -pre and a -post target defined where you can add customized code.
#
# This makefile implements configuration specific macros and targets.


# Include project Makefile
ifeq "${IGNORE_LOCAL}" "TRUE"
# do not include local makefile. User is passing all local related variables already
else
include Makefile
# Include makefile containing local settings
ifeq "$(wildcard nbproject/Makefile-local-default.mk)" "nbproject/Makefile-local-default.mk"
include nbproject/Makefile-local-default.mk
endif
endif

# Environment
MKDIR=gnumkdir -p
RM=rm -f 
MV=mv 
CP=cp 

# Macros
CND_CONF=default
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
IMAGE_TYPE=debug
OUTPUT_SUFFIX=elf
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=${DISTDIR}/SluggyPotter.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
else
IMAGE_TYPE=production
OUTPUT_SUFFIX=hex
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=${DISTDIR}/SluggyPotter.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
endif

ifeq ($(COMPARE_BUILD), true)
COMPARISON_BUILD=-mafrlcsj
else
COMPARISON_BUILD=
endif

# Object Directory
OBJECTDIR=build/${CND_CONF}/${IMAGE_TYPE}

# Distribution Directory
DISTDIR=dist/${CND_CONF}/${IMAGE_TYPE}

# Source Files Quoted if spaced
SOURCEFILES_QUOTED_IF_SPACED=SluggyMain.c SluggyHardware.c SluggyEventCheckers.c SensorService.c CumulativeTestService.c MotorTestService.c SluggyHSM.c SubAvoidanceHSM.c SubOpponentHSM.c SubPerimeterHSM.c SubTowerHSM.c ../../ECE118/src/ES_Framework.c ../../ECE118/src/ES_CheckEvents.c ../../ECE118/src/ES_Timers.c ../../ECE118/src/ES_Queue.c ../../ECE118/src/ES_PostList.c ../../ECE118/src/ES_KeyboardInput.c ../../ECE118/src/ES_TattleTale.c ../../ECE118/src/BOARD.c ../../ECE118/src/serial.c ../../ECE118/src/AD.c ../../ECE118/src/IO_Ports.c ../../ECE118/src/pwm.c ../../ECE118/src/RC_Servo.c ../../ECE118/src/LED.c

# Object Files Quoted if spaced
OBJECTFILES_QUOTED_IF_SPACED=${OBJECTDIR}/SluggyMain.o ${OBJECTDIR}/SluggyHardware.o ${OBJECTDIR}/SluggyEventCheckers.o ${OBJECTDIR}/SensorService.o ${OBJECTDIR}/CumulativeTestService.o ${OBJECTDIR}/MotorTestService.o ${OBJECTDIR}/SluggyHSM.o ${OBJECTDIR}/SubAvoidanceHSM.o ${OBJECTDIR}/SubOpponentHSM.o ${OBJECTDIR}/SubPerimeterHSM.o ${OBJECTDIR}/SubTowerHSM.o ${OBJECTDIR}/_ext/720413242/ES_Framework.o ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o ${OBJECTDIR}/_ext/720413242/ES_Timers.o ${OBJECTDIR}/_ext/720413242/ES_Queue.o ${OBJECTDIR}/_ext/720413242/ES_PostList.o ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o ${OBJECTDIR}/_ext/720413242/BOARD.o ${OBJECTDIR}/_ext/720413242/serial.o ${OBJECTDIR}/_ext/720413242/AD.o ${OBJECTDIR}/_ext/720413242/IO_Ports.o ${OBJECTDIR}/_ext/720413242/pwm.o ${OBJECTDIR}/_ext/720413242/RC_Servo.o ${OBJECTDIR}/_ext/720413242/LED.o
POSSIBLE_DEPFILES=${OBJECTDIR}/SluggyMain.o.d ${OBJECTDIR}/SluggyHardware.o.d ${OBJECTDIR}/SluggyEventCheckers.o.d ${OBJECTDIR}/SensorService.o.d ${OBJECTDIR}/CumulativeTestService.o.d ${OBJECTDIR}/MotorTestService.o.d ${OBJECTDIR}/SluggyHSM.o.d ${OBJECTDIR}/SubAvoidanceHSM.o.d ${OBJECTDIR}/SubOpponentHSM.o.d ${OBJECTDIR}/SubPerimeterHSM.o.d ${OBJECTDIR}/SubTowerHSM.o.d ${OBJECTDIR}/_ext/720413242/ES_Framework.o.d ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o.d ${OBJECTDIR}/_ext/720413242/ES_Timers.o.d ${OBJECTDIR}/_ext/720413242/ES_Queue.o.d ${OBJECTDIR}/_ext/720413242/ES_PostList.o.d ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o.d ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o.d ${OBJECTDIR}/_ext/720413242/BOARD.o.d ${OBJECTDIR}/_ext/720413242/serial.o.d ${OBJECTDIR}/_ext/720413242/AD.o.d ${OBJECTDIR}/_ext/720413242/IO_Ports.o.d ${OBJECTDIR}/_ext/720413242/pwm.o.d ${OBJECTDIR}/_ext/720413242/RC_Servo.o.d ${OBJECTDIR}/_ext/720413242/LED.o.d

# Object Files
OBJECTFILES=${OBJECTDIR}/SluggyMain.o ${OBJECTDIR}/SluggyHardware.o ${OBJECTDIR}/SluggyEventCheckers.o ${OBJECTDIR}/SensorService.o ${OBJECTDIR}/CumulativeTestService.o ${OBJECTDIR}/MotorTestService.o ${OBJECTDIR}/SluggyHSM.o ${OBJECTDIR}/SubAvoidanceHSM.o ${OBJECTDIR}/SubOpponentHSM.o ${OBJECTDIR}/SubPerimeterHSM.o ${OBJECTDIR}/SubTowerHSM.o ${OBJECTDIR}/_ext/720413242/ES_Framework.o ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o ${OBJECTDIR}/_ext/720413242/ES_Timers.o ${OBJECTDIR}/_ext/720413242/ES_Queue.o ${OBJECTDIR}/_ext/720413242/ES_PostList.o ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o ${OBJECTDIR}/_ext/720413242/BOARD.o ${OBJECTDIR}/_ext/720413242/serial.o ${OBJECTDIR}/_ext/720413242/AD.o ${OBJECTDIR}/_ext/720413242/IO_Ports.o ${OBJECTDIR}/_ext/720413242/pwm.o ${OBJECTDIR}/_ext/720413242/RC_Servo.o ${OBJECTDIR}/_ext/720413242/LED.o

# Source Files
SOURCEFILES=SluggyMain.c SluggyHardware.c SluggyEventCheckers.c SensorService.c CumulativeTestService.c MotorTestService.c SluggyHSM.c SubAvoidanceHSM.c SubOpponentHSM.c SubPerimeterHSM.c SubTowerHSM.c ../../ECE118/src/ES_Framework.c ../../ECE118/src/ES_CheckEvents.c ../../ECE118/src/ES_Timers.c ../../ECE118/src/ES_Queue.c ../../ECE118/src/ES_PostList.c ../../ECE118/src/ES_KeyboardInput.c ../../ECE118/src/ES_TattleTale.c ../../ECE118/src/BOARD.c ../../ECE118/src/serial.c ../../ECE118/src/AD.c ../../ECE118/src/IO_Ports.c ../../ECE118/src/pwm.c ../../ECE118/src/RC_Servo.c ../../ECE118/src/LED.c



CFLAGS=
ASFLAGS=
LDLIBSOPTIONS=

############# Tool locations ##########################################
# If you copy a project from one host to another, the path where the  #
# compiler is installed may be different.                             #
# If you open this project with MPLAB X in the new host, this         #
# makefile will be regenerated and the paths will be corrected.       #
#######################################################################
# fixDeps replaces a bunch of sed/cat/printf statements that slow down the build
FIXDEPS=fixDeps

# The following macros may be used in the pre and post step lines
_/_=\\
ShExtension=.bat
Device=PIC32MX320F128H
ProjectDir="C:\Users\divja\OneDrive\Desktop\ece118-final-repo-main\ece118-final-repo-main\final\SluggyPotter.X"
ProjectName=SluggyPotter
ConfName=default
ImagePath="dist\default\${IMAGE_TYPE}\SluggyPotter.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}"
ImageDir="dist\default\${IMAGE_TYPE}"
ImageName="SluggyPotter.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}"
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
IsDebug="true"
else
IsDebug="false"
endif
MDFUHostPath="C:\Program Files\Microchip\MPLABX\v6.35\mplab_platform\mplab-pymdfu\bin\windows\pymdfu-bin.exe"
PYFWImageBuilderPath="C:\Program Files\Microchip\MPLABX\v6.35\mplab_platform\mplab-pymdfu\bin\windows\pyfwimagebuilder-bin.exe"

.build-conf:  .pre ${BUILD_SUBPROJECTS}
ifneq ($(INFORMATION_MESSAGE), )
	@echo $(INFORMATION_MESSAGE)
endif
	${MAKE}  -f nbproject/Makefile-default.mk ${DISTDIR}/SluggyPotter.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}

MP_PROCESSOR_OPTION=32MX320F128H
MP_LINKER_FILE_OPTION=,--script="..\..\ECE118\bootloader320.ld"
# ------------------------------------------------------------------------------------
# Rules for buildStep: assemble
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: assembleWithPreprocess
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: compile
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
${OBJECTDIR}/SluggyMain.o: SluggyMain.c  .generated_files/flags/default/90f09c99ed21390ac8f4bde1da4f26aace7e70d5 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyMain.o.d 
	@${RM} ${OBJECTDIR}/SluggyMain.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyMain.o.d" -o ${OBJECTDIR}/SluggyMain.o SluggyMain.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SluggyHardware.o: SluggyHardware.c  .generated_files/flags/default/884ee3a2caf3d97faa58920d51618b5794470251 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyHardware.o.d 
	@${RM} ${OBJECTDIR}/SluggyHardware.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyHardware.o.d" -o ${OBJECTDIR}/SluggyHardware.o SluggyHardware.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SluggyEventCheckers.o: SluggyEventCheckers.c  .generated_files/flags/default/faa6a45229bee0673e5be6216fc759ab6746b7bb .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyEventCheckers.o.d 
	@${RM} ${OBJECTDIR}/SluggyEventCheckers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyEventCheckers.o.d" -o ${OBJECTDIR}/SluggyEventCheckers.o SluggyEventCheckers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SensorService.o: SensorService.c  .generated_files/flags/default/c57c8f9be6271e16570d676ea53e257a573c9349 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SensorService.o.d 
	@${RM} ${OBJECTDIR}/SensorService.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SensorService.o.d" -o ${OBJECTDIR}/SensorService.o SensorService.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/CumulativeTestService.o: CumulativeTestService.c  .generated_files/flags/default/9d05bb9fd75c2e8e3b8f47edebfb91404e688160 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/CumulativeTestService.o.d 
	@${RM} ${OBJECTDIR}/CumulativeTestService.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/CumulativeTestService.o.d" -o ${OBJECTDIR}/CumulativeTestService.o CumulativeTestService.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/MotorTestService.o: MotorTestService.c  .generated_files/flags/default/38b74b2a4be411a1bb3581f669b9226f95d3e952 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/MotorTestService.o.d 
	@${RM} ${OBJECTDIR}/MotorTestService.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/MotorTestService.o.d" -o ${OBJECTDIR}/MotorTestService.o MotorTestService.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SluggyHSM.o: SluggyHSM.c  .generated_files/flags/default/1253100a8dd7148ab3b36b1298024ed4fff4a5b9 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyHSM.o.d 
	@${RM} ${OBJECTDIR}/SluggyHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyHSM.o.d" -o ${OBJECTDIR}/SluggyHSM.o SluggyHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SubAvoidanceHSM.o: SubAvoidanceHSM.c  .generated_files/flags/default/3fc68051363585779cda9c7d1cf7852ff0690cc .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubAvoidanceHSM.o.d 
	@${RM} ${OBJECTDIR}/SubAvoidanceHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubAvoidanceHSM.o.d" -o ${OBJECTDIR}/SubAvoidanceHSM.o SubAvoidanceHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SubOpponentHSM.o: SubOpponentHSM.c  .generated_files/flags/default/1dcfd92d3f52eb3955af5b5e29d569195332833 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubOpponentHSM.o.d 
	@${RM} ${OBJECTDIR}/SubOpponentHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubOpponentHSM.o.d" -o ${OBJECTDIR}/SubOpponentHSM.o SubOpponentHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SubPerimeterHSM.o: SubPerimeterHSM.c  .generated_files/flags/default/85e519be63358ade4d4a5cae40e9404424427564 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubPerimeterHSM.o.d 
	@${RM} ${OBJECTDIR}/SubPerimeterHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubPerimeterHSM.o.d" -o ${OBJECTDIR}/SubPerimeterHSM.o SubPerimeterHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SubTowerHSM.o: SubTowerHSM.c  .generated_files/flags/default/2f1e4106e5ac2fe4c7e287f3240bf6f234e34019 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubTowerHSM.o.d 
	@${RM} ${OBJECTDIR}/SubTowerHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubTowerHSM.o.d" -o ${OBJECTDIR}/SubTowerHSM.o SubTowerHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_Framework.o: ../../ECE118/src/ES_Framework.c  .generated_files/flags/default/24a684da4453b4ed1aca6ada93508f75cd2809bb .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Framework.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Framework.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_Framework.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_Framework.o ../../ECE118/src/ES_Framework.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o: ../../ECE118/src/ES_CheckEvents.c  .generated_files/flags/default/730c0b1500c1690e529ce4c1a4fedfe6d8b4a6ba .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o ../../ECE118/src/ES_CheckEvents.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_Timers.o: ../../ECE118/src/ES_Timers.c  .generated_files/flags/default/6d363901e1615f8955849d5bb4b66ceead952d52 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Timers.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Timers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_Timers.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_Timers.o ../../ECE118/src/ES_Timers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_Queue.o: ../../ECE118/src/ES_Queue.c  .generated_files/flags/default/4168d74c4dff3c95e7e475ad8b37992714d808fe .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Queue.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Queue.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_Queue.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_Queue.o ../../ECE118/src/ES_Queue.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_PostList.o: ../../ECE118/src/ES_PostList.c  .generated_files/flags/default/720673cd26183f885f7b3c8260629e5f1c3cdd7b .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_PostList.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_PostList.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_PostList.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_PostList.o ../../ECE118/src/ES_PostList.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o: ../../ECE118/src/ES_KeyboardInput.c  .generated_files/flags/default/86093fc94a9ef429c30697a3465355def6d93395 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o ../../ECE118/src/ES_KeyboardInput.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_TattleTale.o: ../../ECE118/src/ES_TattleTale.c  .generated_files/flags/default/f0617cb690683294080f8221c383abbb8d16d6b4 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_TattleTale.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o ../../ECE118/src/ES_TattleTale.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/BOARD.o: ../../ECE118/src/BOARD.c  .generated_files/flags/default/f1570f1e5713e89afc00f2c6779828903a144846 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/BOARD.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/BOARD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/BOARD.o.d" -o ${OBJECTDIR}/_ext/720413242/BOARD.o ../../ECE118/src/BOARD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/serial.o: ../../ECE118/src/serial.c  .generated_files/flags/default/618f058ecfdf54596045a67c3f895e4c825e2624 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/serial.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/serial.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/serial.o.d" -o ${OBJECTDIR}/_ext/720413242/serial.o ../../ECE118/src/serial.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/AD.o: ../../ECE118/src/AD.c  .generated_files/flags/default/8d0b151929dbf21b02a1fe759edee3435a5c6692 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/AD.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/AD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/AD.o.d" -o ${OBJECTDIR}/_ext/720413242/AD.o ../../ECE118/src/AD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/IO_Ports.o: ../../ECE118/src/IO_Ports.c  .generated_files/flags/default/6e1bc2d307034b8a0e7e8344efb310408706d4c7 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/IO_Ports.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/IO_Ports.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/IO_Ports.o.d" -o ${OBJECTDIR}/_ext/720413242/IO_Ports.o ../../ECE118/src/IO_Ports.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/pwm.o: ../../ECE118/src/pwm.c  .generated_files/flags/default/86d8bd8f57250d8630abf69629c4828bc27e3f94 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/pwm.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/pwm.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/pwm.o.d" -o ${OBJECTDIR}/_ext/720413242/pwm.o ../../ECE118/src/pwm.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/RC_Servo.o: ../../ECE118/src/RC_Servo.c  .generated_files/flags/default/df65d36778edcbe88af677f4b1016c044a70c4e9 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/RC_Servo.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/RC_Servo.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/RC_Servo.o.d" -o ${OBJECTDIR}/_ext/720413242/RC_Servo.o ../../ECE118/src/RC_Servo.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/LED.o: ../../ECE118/src/LED.c  .generated_files/flags/default/7a9b560e3e1fc7b99692aae44424c3684dfcfc45 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/LED.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/LED.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/LED.o.d" -o ${OBJECTDIR}/_ext/720413242/LED.o ../../ECE118/src/LED.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
else
${OBJECTDIR}/SluggyMain.o: SluggyMain.c  .generated_files/flags/default/323a2393dad9fb13c6fe31a16ec54315c75281b9 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyMain.o.d 
	@${RM} ${OBJECTDIR}/SluggyMain.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyMain.o.d" -o ${OBJECTDIR}/SluggyMain.o SluggyMain.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SluggyHardware.o: SluggyHardware.c  .generated_files/flags/default/dcd62eab5976d540b35903fe736286e83801cc59 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyHardware.o.d 
	@${RM} ${OBJECTDIR}/SluggyHardware.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyHardware.o.d" -o ${OBJECTDIR}/SluggyHardware.o SluggyHardware.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SluggyEventCheckers.o: SluggyEventCheckers.c  .generated_files/flags/default/8cb188c8de2d856f7f9204e953b26d65742c6496 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyEventCheckers.o.d 
	@${RM} ${OBJECTDIR}/SluggyEventCheckers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyEventCheckers.o.d" -o ${OBJECTDIR}/SluggyEventCheckers.o SluggyEventCheckers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SensorService.o: SensorService.c  .generated_files/flags/default/8570a9b0dc194f1729cc794e5f236319492edc40 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SensorService.o.d 
	@${RM} ${OBJECTDIR}/SensorService.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SensorService.o.d" -o ${OBJECTDIR}/SensorService.o SensorService.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/CumulativeTestService.o: CumulativeTestService.c  .generated_files/flags/default/7ac458ce31298aeb892d46131883823f4fafee7 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/CumulativeTestService.o.d 
	@${RM} ${OBJECTDIR}/CumulativeTestService.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/CumulativeTestService.o.d" -o ${OBJECTDIR}/CumulativeTestService.o CumulativeTestService.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/MotorTestService.o: MotorTestService.c  .generated_files/flags/default/a7e2704ae70fa217ac6df5042975b527d2cff614 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/MotorTestService.o.d 
	@${RM} ${OBJECTDIR}/MotorTestService.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/MotorTestService.o.d" -o ${OBJECTDIR}/MotorTestService.o MotorTestService.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SluggyHSM.o: SluggyHSM.c  .generated_files/flags/default/a2c35de15fe08780af9bbdb0aeedc124c2436d9b .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyHSM.o.d 
	@${RM} ${OBJECTDIR}/SluggyHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyHSM.o.d" -o ${OBJECTDIR}/SluggyHSM.o SluggyHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SubAvoidanceHSM.o: SubAvoidanceHSM.c  .generated_files/flags/default/8412b97460b429e7944542684de618fe35c378bf .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubAvoidanceHSM.o.d 
	@${RM} ${OBJECTDIR}/SubAvoidanceHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubAvoidanceHSM.o.d" -o ${OBJECTDIR}/SubAvoidanceHSM.o SubAvoidanceHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SubOpponentHSM.o: SubOpponentHSM.c  .generated_files/flags/default/d5a1f1e0ab48222090d099054938428279c2fc3e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubOpponentHSM.o.d 
	@${RM} ${OBJECTDIR}/SubOpponentHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubOpponentHSM.o.d" -o ${OBJECTDIR}/SubOpponentHSM.o SubOpponentHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SubPerimeterHSM.o: SubPerimeterHSM.c  .generated_files/flags/default/bbea1e830c5d7e220059510bf1180a4b68640740 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubPerimeterHSM.o.d 
	@${RM} ${OBJECTDIR}/SubPerimeterHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubPerimeterHSM.o.d" -o ${OBJECTDIR}/SubPerimeterHSM.o SubPerimeterHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SubTowerHSM.o: SubTowerHSM.c  .generated_files/flags/default/402e87ec729e1041ac0c886a3e08d66c3d7c5bce .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubTowerHSM.o.d 
	@${RM} ${OBJECTDIR}/SubTowerHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubTowerHSM.o.d" -o ${OBJECTDIR}/SubTowerHSM.o SubTowerHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_Framework.o: ../../ECE118/src/ES_Framework.c  .generated_files/flags/default/c5696328c593ea06e0bd5fd99d45dcc1d600d65 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Framework.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Framework.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_Framework.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_Framework.o ../../ECE118/src/ES_Framework.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o: ../../ECE118/src/ES_CheckEvents.c  .generated_files/flags/default/15e691547da5fcd9718cac47da2d5394feabad6e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o ../../ECE118/src/ES_CheckEvents.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_Timers.o: ../../ECE118/src/ES_Timers.c  .generated_files/flags/default/da01f5d81c07d2a69f9b190d83ce361d07e10be .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Timers.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Timers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_Timers.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_Timers.o ../../ECE118/src/ES_Timers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_Queue.o: ../../ECE118/src/ES_Queue.c  .generated_files/flags/default/77489027f916026a6e74efec736724cad79e48d9 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Queue.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Queue.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_Queue.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_Queue.o ../../ECE118/src/ES_Queue.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_PostList.o: ../../ECE118/src/ES_PostList.c  .generated_files/flags/default/5d75f71f59f43b53e64d6d7730e89e5324a75d0e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_PostList.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_PostList.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_PostList.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_PostList.o ../../ECE118/src/ES_PostList.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o: ../../ECE118/src/ES_KeyboardInput.c  .generated_files/flags/default/e055e44e2ede7221b47820ddd13151767a522010 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o ../../ECE118/src/ES_KeyboardInput.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_TattleTale.o: ../../ECE118/src/ES_TattleTale.c  .generated_files/flags/default/6fc046b31b9b67e16ebf9330ec759851ed08a50f .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_TattleTale.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o ../../ECE118/src/ES_TattleTale.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/BOARD.o: ../../ECE118/src/BOARD.c  .generated_files/flags/default/627efb7b063f78160cbfbc3950925ba8fd3a0a8f .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/BOARD.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/BOARD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/BOARD.o.d" -o ${OBJECTDIR}/_ext/720413242/BOARD.o ../../ECE118/src/BOARD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/serial.o: ../../ECE118/src/serial.c  .generated_files/flags/default/ef71ccf02d50ad9a8fc4d99a8fe1c1d9813e085e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/serial.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/serial.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/serial.o.d" -o ${OBJECTDIR}/_ext/720413242/serial.o ../../ECE118/src/serial.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/AD.o: ../../ECE118/src/AD.c  .generated_files/flags/default/8ba6e36e9a0beef2b769d1ed592219c6598d74cf .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/AD.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/AD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/AD.o.d" -o ${OBJECTDIR}/_ext/720413242/AD.o ../../ECE118/src/AD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/IO_Ports.o: ../../ECE118/src/IO_Ports.c  .generated_files/flags/default/784c03398bcf724ada8c07000e26d79d14ce95d5 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/IO_Ports.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/IO_Ports.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/IO_Ports.o.d" -o ${OBJECTDIR}/_ext/720413242/IO_Ports.o ../../ECE118/src/IO_Ports.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/pwm.o: ../../ECE118/src/pwm.c  .generated_files/flags/default/5bc27841ef26daafea71609fdcea9bdb812dcdd0 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/pwm.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/pwm.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/pwm.o.d" -o ${OBJECTDIR}/_ext/720413242/pwm.o ../../ECE118/src/pwm.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/RC_Servo.o: ../../ECE118/src/RC_Servo.c  .generated_files/flags/default/b960f9fbdeab51e67d9362ad448eaaf9740fd664 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/RC_Servo.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/RC_Servo.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/RC_Servo.o.d" -o ${OBJECTDIR}/_ext/720413242/RC_Servo.o ../../ECE118/src/RC_Servo.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/LED.o: ../../ECE118/src/LED.c  .generated_files/flags/default/ccbdf5e23a12ba1ec42e4d8cc7cfb34cab512bd7 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/LED.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/LED.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/LED.o.d" -o ${OBJECTDIR}/_ext/720413242/LED.o ../../ECE118/src/LED.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: compileCPP
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: link
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
${DISTDIR}/SluggyPotter.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk    ../../ECE118/bootloader320.ld
	@${MKDIR} ${DISTDIR} 
	${MP_CC} $(MP_EXTRA_LD_PRE) -g -mdebugger -D__MPLAB_DEBUGGER_SIMULATOR=1 -mprocessor=$(MP_PROCESSOR_OPTION)  -o ${DISTDIR}/SluggyPotter.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX} ${OBJECTFILES_QUOTED_IF_SPACED}          -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)      -Wl,--defsym=__MPLAB_BUILD=1$(MP_EXTRA_LD_POST)$(MP_LINKER_FILE_OPTION),--defsym=__MPLAB_DEBUG=1,--defsym=__DEBUG=1,-D=__DEBUG_D,--defsym=__MPLAB_DEBUGGER_SIMULATOR=1,--defsym=_min_heap_size=10,--no-code-in-dinit,--no-dinit-in-serial-mem,-Map="${DISTDIR}/${PROJECTNAME}.${IMAGE_TYPE}.map",--memorysummary,${DISTDIR}/memoryfile.xml -mdfp="${DFP_DIR}"
	
else
${DISTDIR}/SluggyPotter.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk   ../../ECE118/bootloader320.ld
	@${MKDIR} ${DISTDIR} 
	${MP_CC} $(MP_EXTRA_LD_PRE)  -mprocessor=$(MP_PROCESSOR_OPTION)  -o ${DISTDIR}/SluggyPotter.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX} ${OBJECTFILES_QUOTED_IF_SPACED}          -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -Wl,--defsym=__MPLAB_BUILD=1$(MP_EXTRA_LD_POST)$(MP_LINKER_FILE_OPTION),--defsym=_min_heap_size=10,--no-code-in-dinit,--no-dinit-in-serial-mem,-Map="${DISTDIR}/${PROJECTNAME}.${IMAGE_TYPE}.map",--memorysummary,${DISTDIR}/memoryfile.xml -mdfp="${DFP_DIR}"
	${MP_CC_DIR}\\xc32-bin2hex ${DISTDIR}/SluggyPotter.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX} 
endif

.pre:
	@echo "--------------------------------------"
	@echo "User defined pre-build step: [python -X utf8=0 ../../ECE118/scripts/Enum_To_String.py]"
	@python -X utf8=0 ../../ECE118/scripts/Enum_To_String.py
	@echo "--------------------------------------"

# Subprojects
.build-subprojects:


# Subprojects
.clean-subprojects:

# Clean Targets
.clean-conf: ${CLEAN_SUBPROJECTS}
	${RM} -r ${OBJECTDIR}
	${RM} -r ${DISTDIR}

# Enable dependency checking
.dep.inc: .depcheck-impl

DEPFILES=$(wildcard ${POSSIBLE_DEPFILES})
ifneq (${DEPFILES},)
include ${DEPFILES}
endif
