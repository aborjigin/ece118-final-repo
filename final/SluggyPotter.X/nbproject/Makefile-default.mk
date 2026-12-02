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
ProjectDir="C:\Users\bc200\Nextcloud\ece118\final\SluggyPotter.X"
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
${OBJECTDIR}/SluggyMain.o: SluggyMain.c  .generated_files/flags/default/58d32c81bbea2669f68ba068006769225e705713 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyMain.o.d 
	@${RM} ${OBJECTDIR}/SluggyMain.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyMain.o.d" -o ${OBJECTDIR}/SluggyMain.o SluggyMain.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SluggyHardware.o: SluggyHardware.c  .generated_files/flags/default/cd9dcff1925c0aa0021980e0a714ce560ff5ecfc .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyHardware.o.d 
	@${RM} ${OBJECTDIR}/SluggyHardware.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyHardware.o.d" -o ${OBJECTDIR}/SluggyHardware.o SluggyHardware.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SluggyEventCheckers.o: SluggyEventCheckers.c  .generated_files/flags/default/a2b542d1ab3fd21ce28f3fbe51909ed3a79b48c1 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyEventCheckers.o.d 
	@${RM} ${OBJECTDIR}/SluggyEventCheckers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyEventCheckers.o.d" -o ${OBJECTDIR}/SluggyEventCheckers.o SluggyEventCheckers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SensorService.o: SensorService.c  .generated_files/flags/default/45f9d9997c9b90b4e694404aa9a26615ac9158aa .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SensorService.o.d 
	@${RM} ${OBJECTDIR}/SensorService.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SensorService.o.d" -o ${OBJECTDIR}/SensorService.o SensorService.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/CumulativeTestService.o: CumulativeTestService.c  .generated_files/flags/default/6153e45d70e1316b8c0b1d68902b907ca04edb22 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/CumulativeTestService.o.d 
	@${RM} ${OBJECTDIR}/CumulativeTestService.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/CumulativeTestService.o.d" -o ${OBJECTDIR}/CumulativeTestService.o CumulativeTestService.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/MotorTestService.o: MotorTestService.c  .generated_files/flags/default/f07c29c4c297a9504b3b6948c102762827b3617 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/MotorTestService.o.d 
	@${RM} ${OBJECTDIR}/MotorTestService.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/MotorTestService.o.d" -o ${OBJECTDIR}/MotorTestService.o MotorTestService.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SluggyHSM.o: SluggyHSM.c  .generated_files/flags/default/c9ffc555f3f1632c74dad682d99622972d0c6fa9 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyHSM.o.d 
	@${RM} ${OBJECTDIR}/SluggyHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyHSM.o.d" -o ${OBJECTDIR}/SluggyHSM.o SluggyHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SubAvoidanceHSM.o: SubAvoidanceHSM.c  .generated_files/flags/default/787fdd3424230ff76d609de6d886b90a6487339b .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubAvoidanceHSM.o.d 
	@${RM} ${OBJECTDIR}/SubAvoidanceHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubAvoidanceHSM.o.d" -o ${OBJECTDIR}/SubAvoidanceHSM.o SubAvoidanceHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SubOpponentHSM.o: SubOpponentHSM.c  .generated_files/flags/default/6838735d87f0b48400cb9f1895ad96f5e5b483d9 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubOpponentHSM.o.d 
	@${RM} ${OBJECTDIR}/SubOpponentHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubOpponentHSM.o.d" -o ${OBJECTDIR}/SubOpponentHSM.o SubOpponentHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SubPerimeterHSM.o: SubPerimeterHSM.c  .generated_files/flags/default/f3b5681e718a9543b701b8cd0efa28bca0971865 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubPerimeterHSM.o.d 
	@${RM} ${OBJECTDIR}/SubPerimeterHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubPerimeterHSM.o.d" -o ${OBJECTDIR}/SubPerimeterHSM.o SubPerimeterHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SubTowerHSM.o: SubTowerHSM.c  .generated_files/flags/default/1cbfaa9bb3b9687b0aa0669bdcd5e33c7b78afb1 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubTowerHSM.o.d 
	@${RM} ${OBJECTDIR}/SubTowerHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubTowerHSM.o.d" -o ${OBJECTDIR}/SubTowerHSM.o SubTowerHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_Framework.o: ../../ECE118/src/ES_Framework.c  .generated_files/flags/default/c81a0a1374277cdb3d3262f88c5faa47a249855d .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Framework.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Framework.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_Framework.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_Framework.o ../../ECE118/src/ES_Framework.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o: ../../ECE118/src/ES_CheckEvents.c  .generated_files/flags/default/49413ace22452c5a50410e06834da3daa94f4b76 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o ../../ECE118/src/ES_CheckEvents.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_Timers.o: ../../ECE118/src/ES_Timers.c  .generated_files/flags/default/cc7dd07a3b77620652aeaf36a9c6d4b392e8dffd .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Timers.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Timers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_Timers.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_Timers.o ../../ECE118/src/ES_Timers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_Queue.o: ../../ECE118/src/ES_Queue.c  .generated_files/flags/default/5ad1ee6daf968e4847178a6c6785712ccd6b65b0 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Queue.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Queue.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_Queue.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_Queue.o ../../ECE118/src/ES_Queue.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_PostList.o: ../../ECE118/src/ES_PostList.c  .generated_files/flags/default/8813db432ed5eb43f84dff99707f7e5902a55770 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_PostList.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_PostList.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_PostList.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_PostList.o ../../ECE118/src/ES_PostList.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o: ../../ECE118/src/ES_KeyboardInput.c  .generated_files/flags/default/1216f27f5dee086e54695d668335e03fceccdb6a .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o ../../ECE118/src/ES_KeyboardInput.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_TattleTale.o: ../../ECE118/src/ES_TattleTale.c  .generated_files/flags/default/4c159c7cba70d825ecee8e7f253e3da97008c664 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_TattleTale.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o ../../ECE118/src/ES_TattleTale.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/BOARD.o: ../../ECE118/src/BOARD.c  .generated_files/flags/default/2db33f6240446f80271dc54e2277a6fcd7c7179b .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/BOARD.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/BOARD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/BOARD.o.d" -o ${OBJECTDIR}/_ext/720413242/BOARD.o ../../ECE118/src/BOARD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/serial.o: ../../ECE118/src/serial.c  .generated_files/flags/default/3744fd77deebb5163901bcfe922a61182232a5ad .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/serial.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/serial.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/serial.o.d" -o ${OBJECTDIR}/_ext/720413242/serial.o ../../ECE118/src/serial.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/AD.o: ../../ECE118/src/AD.c  .generated_files/flags/default/8ddc1789315dce28981ec3beee69ad0fcd233e3c .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/AD.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/AD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/AD.o.d" -o ${OBJECTDIR}/_ext/720413242/AD.o ../../ECE118/src/AD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/IO_Ports.o: ../../ECE118/src/IO_Ports.c  .generated_files/flags/default/4d84d0ad00628d2923128a95c49807375a77f83 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/IO_Ports.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/IO_Ports.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/IO_Ports.o.d" -o ${OBJECTDIR}/_ext/720413242/IO_Ports.o ../../ECE118/src/IO_Ports.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/pwm.o: ../../ECE118/src/pwm.c  .generated_files/flags/default/e6c50cac3d0c878cb1ead958214f61cdfade9956 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/pwm.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/pwm.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/pwm.o.d" -o ${OBJECTDIR}/_ext/720413242/pwm.o ../../ECE118/src/pwm.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/RC_Servo.o: ../../ECE118/src/RC_Servo.c  .generated_files/flags/default/d7e054acff4f0b570e6ce450f00053ca46379390 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/RC_Servo.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/RC_Servo.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/RC_Servo.o.d" -o ${OBJECTDIR}/_ext/720413242/RC_Servo.o ../../ECE118/src/RC_Servo.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/LED.o: ../../ECE118/src/LED.c  .generated_files/flags/default/7c44f00e9d19683d8edc1d45dce5cfb1960c296d .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/LED.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/LED.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/LED.o.d" -o ${OBJECTDIR}/_ext/720413242/LED.o ../../ECE118/src/LED.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
else
${OBJECTDIR}/SluggyMain.o: SluggyMain.c  .generated_files/flags/default/5469adcd698b37ae75ab90d2aead8ea5a50287a1 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyMain.o.d 
	@${RM} ${OBJECTDIR}/SluggyMain.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyMain.o.d" -o ${OBJECTDIR}/SluggyMain.o SluggyMain.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SluggyHardware.o: SluggyHardware.c  .generated_files/flags/default/ee4e7fdc70c2d04f4370ddc3b7669e0407996b5c .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyHardware.o.d 
	@${RM} ${OBJECTDIR}/SluggyHardware.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyHardware.o.d" -o ${OBJECTDIR}/SluggyHardware.o SluggyHardware.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SluggyEventCheckers.o: SluggyEventCheckers.c  .generated_files/flags/default/f722677d00fa5673698dd2b83f9331565b5649a7 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyEventCheckers.o.d 
	@${RM} ${OBJECTDIR}/SluggyEventCheckers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyEventCheckers.o.d" -o ${OBJECTDIR}/SluggyEventCheckers.o SluggyEventCheckers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SensorService.o: SensorService.c  .generated_files/flags/default/3bfed9dba2696a383905393c580c5260547a7ce6 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SensorService.o.d 
	@${RM} ${OBJECTDIR}/SensorService.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SensorService.o.d" -o ${OBJECTDIR}/SensorService.o SensorService.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/CumulativeTestService.o: CumulativeTestService.c  .generated_files/flags/default/fb035767ce41eb85e25e0f976f316a1c8309fb58 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/CumulativeTestService.o.d 
	@${RM} ${OBJECTDIR}/CumulativeTestService.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/CumulativeTestService.o.d" -o ${OBJECTDIR}/CumulativeTestService.o CumulativeTestService.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/MotorTestService.o: MotorTestService.c  .generated_files/flags/default/8cc002530e1ce95fdd41739ab8d6aec55af8e5d6 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/MotorTestService.o.d 
	@${RM} ${OBJECTDIR}/MotorTestService.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/MotorTestService.o.d" -o ${OBJECTDIR}/MotorTestService.o MotorTestService.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SluggyHSM.o: SluggyHSM.c  .generated_files/flags/default/8e38e5c1a9f5292093e2a8bf0de815ac1c7ec640 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyHSM.o.d 
	@${RM} ${OBJECTDIR}/SluggyHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyHSM.o.d" -o ${OBJECTDIR}/SluggyHSM.o SluggyHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SubAvoidanceHSM.o: SubAvoidanceHSM.c  .generated_files/flags/default/3811cd1928282f659962a9bd82f2866e6585264 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubAvoidanceHSM.o.d 
	@${RM} ${OBJECTDIR}/SubAvoidanceHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubAvoidanceHSM.o.d" -o ${OBJECTDIR}/SubAvoidanceHSM.o SubAvoidanceHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SubOpponentHSM.o: SubOpponentHSM.c  .generated_files/flags/default/45f19655b86b5ba668164afbe36daa682a231427 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubOpponentHSM.o.d 
	@${RM} ${OBJECTDIR}/SubOpponentHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubOpponentHSM.o.d" -o ${OBJECTDIR}/SubOpponentHSM.o SubOpponentHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SubPerimeterHSM.o: SubPerimeterHSM.c  .generated_files/flags/default/b8dc7636a1566aba58ba58e4ff2bb68e4103c6ea .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubPerimeterHSM.o.d 
	@${RM} ${OBJECTDIR}/SubPerimeterHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubPerimeterHSM.o.d" -o ${OBJECTDIR}/SubPerimeterHSM.o SubPerimeterHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/SubTowerHSM.o: SubTowerHSM.c  .generated_files/flags/default/a2e60d4e306f0f7f3e8496140e0e35c816f0d5c1 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubTowerHSM.o.d 
	@${RM} ${OBJECTDIR}/SubTowerHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubTowerHSM.o.d" -o ${OBJECTDIR}/SubTowerHSM.o SubTowerHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_Framework.o: ../../ECE118/src/ES_Framework.c  .generated_files/flags/default/22bfcc119b5f0b86bf892f9a058a07e98ef9f4df .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Framework.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Framework.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_Framework.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_Framework.o ../../ECE118/src/ES_Framework.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o: ../../ECE118/src/ES_CheckEvents.c  .generated_files/flags/default/a36d10b5bf627801b7c21ff9a7844fcc3f18e6fe .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o ../../ECE118/src/ES_CheckEvents.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_Timers.o: ../../ECE118/src/ES_Timers.c  .generated_files/flags/default/add9eae8aea58cba7d9921bee25e7df5a04b483b .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Timers.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Timers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_Timers.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_Timers.o ../../ECE118/src/ES_Timers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_Queue.o: ../../ECE118/src/ES_Queue.c  .generated_files/flags/default/1492d8eb4e7f705f3e4f85e9f34a1d38441e8920 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Queue.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Queue.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_Queue.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_Queue.o ../../ECE118/src/ES_Queue.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_PostList.o: ../../ECE118/src/ES_PostList.c  .generated_files/flags/default/40f82e1ef0ff9ea54015f69c3aaaaff7fc88afe1 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_PostList.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_PostList.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_PostList.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_PostList.o ../../ECE118/src/ES_PostList.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o: ../../ECE118/src/ES_KeyboardInput.c  .generated_files/flags/default/be583b0d8f3529ac8c1e8f50970c61f32606ee5a .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o ../../ECE118/src/ES_KeyboardInput.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/ES_TattleTale.o: ../../ECE118/src/ES_TattleTale.c  .generated_files/flags/default/8b764dbff1ea9bb436cf8da3cce089fae3613be5 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_TattleTale.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o ../../ECE118/src/ES_TattleTale.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/BOARD.o: ../../ECE118/src/BOARD.c  .generated_files/flags/default/d92f3b367559d606caf35f215a0eca158ed57dc3 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/BOARD.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/BOARD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/BOARD.o.d" -o ${OBJECTDIR}/_ext/720413242/BOARD.o ../../ECE118/src/BOARD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/serial.o: ../../ECE118/src/serial.c  .generated_files/flags/default/d54f90ec8c0563001878b18db1180a6987b445b9 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/serial.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/serial.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/serial.o.d" -o ${OBJECTDIR}/_ext/720413242/serial.o ../../ECE118/src/serial.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/AD.o: ../../ECE118/src/AD.c  .generated_files/flags/default/1569a52aa34a0fea041fdf13c1445a487f9aa0fe .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/AD.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/AD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/AD.o.d" -o ${OBJECTDIR}/_ext/720413242/AD.o ../../ECE118/src/AD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/IO_Ports.o: ../../ECE118/src/IO_Ports.c  .generated_files/flags/default/8903c376ce031f482101dce25be331221a5fad54 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/IO_Ports.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/IO_Ports.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/IO_Ports.o.d" -o ${OBJECTDIR}/_ext/720413242/IO_Ports.o ../../ECE118/src/IO_Ports.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/pwm.o: ../../ECE118/src/pwm.c  .generated_files/flags/default/42f65237aaead435c8576dfc6ff21bc41cabaa8 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/pwm.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/pwm.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/pwm.o.d" -o ${OBJECTDIR}/_ext/720413242/pwm.o ../../ECE118/src/pwm.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/RC_Servo.o: ../../ECE118/src/RC_Servo.c  .generated_files/flags/default/5609459b99be96ee6705ab1d9d06d7ff5273dcf1 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/RC_Servo.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/RC_Servo.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/RC_Servo.o.d" -o ${OBJECTDIR}/_ext/720413242/RC_Servo.o ../../ECE118/src/RC_Servo.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/720413242/LED.o: ../../ECE118/src/LED.c  .generated_files/flags/default/c3a9fd461789f9cdf55d75bdb3db3126d52b731d .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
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
