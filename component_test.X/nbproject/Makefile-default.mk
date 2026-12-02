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
MKDIR=mkdir -p
RM=rm -f 
MV=mv 
CP=cp 

# Macros
CND_CONF=default
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
IMAGE_TYPE=debug
OUTPUT_SUFFIX=elf
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=${DISTDIR}/component_test.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
else
IMAGE_TYPE=production
OUTPUT_SUFFIX=hex
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=${DISTDIR}/component_test.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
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
SOURCEFILES_QUOTED_IF_SPACED=/Users/aborjigin/ece118-final-repo/ECE118/src/AD.c /Users/aborjigin/ece118-final-repo/ECE118/src/BOARD.c /Users/aborjigin/ece118-final-repo/ECE118/src/ES_CheckEvents.c /Users/aborjigin/ece118-final-repo/ECE118/src/ES_Framework.c /Users/aborjigin/ece118-final-repo/ECE118/src/ES_KeyboardInput.c /Users/aborjigin/ece118-final-repo/ECE118/src/ES_PostList.c /Users/aborjigin/ece118-final-repo/ECE118/src/ES_Queue.c /Users/aborjigin/ece118-final-repo/ECE118/src/ES_TattleTale.c /Users/aborjigin/ece118-final-repo/ECE118/src/ES_Timers.c /Users/aborjigin/ece118-final-repo/ECE118/src/IO_Ports.c /Users/aborjigin/ece118-final-repo/ECE118/src/LED.c /Users/aborjigin/ece118-final-repo/ECE118/src/pwm.c /Users/aborjigin/ece118-final-repo/ECE118/src/RC_Servo.c /Users/aborjigin/ece118-final-repo/ECE118/src/roach.c /Users/aborjigin/ece118-final-repo/ECE118/src/serial.c /Users/aborjigin/ece118-final-repo/ECE118/src/timers.c /Users/aborjigin/ece118-final-repo/component_test.X/tape_sensor.c /Users/aborjigin/ece118-final-repo/component_test.X/beacon_detector.c /Users/aborjigin/ece118-final-repo/component_test.X/drive_motor.c /Users/aborjigin/ece118-final-repo/component_test.X/gate_servo.c /Users/aborjigin/ece118-final-repo/component_test.X/bumper_switches.c

# Object Files Quoted if spaced
OBJECTFILES_QUOTED_IF_SPACED=${OBJECTDIR}/_ext/1803043316/AD.o ${OBJECTDIR}/_ext/1803043316/BOARD.o ${OBJECTDIR}/_ext/1803043316/ES_CheckEvents.o ${OBJECTDIR}/_ext/1803043316/ES_Framework.o ${OBJECTDIR}/_ext/1803043316/ES_KeyboardInput.o ${OBJECTDIR}/_ext/1803043316/ES_PostList.o ${OBJECTDIR}/_ext/1803043316/ES_Queue.o ${OBJECTDIR}/_ext/1803043316/ES_TattleTale.o ${OBJECTDIR}/_ext/1803043316/ES_Timers.o ${OBJECTDIR}/_ext/1803043316/IO_Ports.o ${OBJECTDIR}/_ext/1803043316/LED.o ${OBJECTDIR}/_ext/1803043316/pwm.o ${OBJECTDIR}/_ext/1803043316/RC_Servo.o ${OBJECTDIR}/_ext/1803043316/roach.o ${OBJECTDIR}/_ext/1803043316/serial.o ${OBJECTDIR}/_ext/1803043316/timers.o ${OBJECTDIR}/_ext/1156796188/tape_sensor.o ${OBJECTDIR}/_ext/1156796188/beacon_detector.o ${OBJECTDIR}/_ext/1156796188/drive_motor.o ${OBJECTDIR}/_ext/1156796188/gate_servo.o ${OBJECTDIR}/_ext/1156796188/bumper_switches.o
POSSIBLE_DEPFILES=${OBJECTDIR}/_ext/1803043316/AD.o.d ${OBJECTDIR}/_ext/1803043316/BOARD.o.d ${OBJECTDIR}/_ext/1803043316/ES_CheckEvents.o.d ${OBJECTDIR}/_ext/1803043316/ES_Framework.o.d ${OBJECTDIR}/_ext/1803043316/ES_KeyboardInput.o.d ${OBJECTDIR}/_ext/1803043316/ES_PostList.o.d ${OBJECTDIR}/_ext/1803043316/ES_Queue.o.d ${OBJECTDIR}/_ext/1803043316/ES_TattleTale.o.d ${OBJECTDIR}/_ext/1803043316/ES_Timers.o.d ${OBJECTDIR}/_ext/1803043316/IO_Ports.o.d ${OBJECTDIR}/_ext/1803043316/LED.o.d ${OBJECTDIR}/_ext/1803043316/pwm.o.d ${OBJECTDIR}/_ext/1803043316/RC_Servo.o.d ${OBJECTDIR}/_ext/1803043316/roach.o.d ${OBJECTDIR}/_ext/1803043316/serial.o.d ${OBJECTDIR}/_ext/1803043316/timers.o.d ${OBJECTDIR}/_ext/1156796188/tape_sensor.o.d ${OBJECTDIR}/_ext/1156796188/beacon_detector.o.d ${OBJECTDIR}/_ext/1156796188/drive_motor.o.d ${OBJECTDIR}/_ext/1156796188/gate_servo.o.d ${OBJECTDIR}/_ext/1156796188/bumper_switches.o.d

# Object Files
OBJECTFILES=${OBJECTDIR}/_ext/1803043316/AD.o ${OBJECTDIR}/_ext/1803043316/BOARD.o ${OBJECTDIR}/_ext/1803043316/ES_CheckEvents.o ${OBJECTDIR}/_ext/1803043316/ES_Framework.o ${OBJECTDIR}/_ext/1803043316/ES_KeyboardInput.o ${OBJECTDIR}/_ext/1803043316/ES_PostList.o ${OBJECTDIR}/_ext/1803043316/ES_Queue.o ${OBJECTDIR}/_ext/1803043316/ES_TattleTale.o ${OBJECTDIR}/_ext/1803043316/ES_Timers.o ${OBJECTDIR}/_ext/1803043316/IO_Ports.o ${OBJECTDIR}/_ext/1803043316/LED.o ${OBJECTDIR}/_ext/1803043316/pwm.o ${OBJECTDIR}/_ext/1803043316/RC_Servo.o ${OBJECTDIR}/_ext/1803043316/roach.o ${OBJECTDIR}/_ext/1803043316/serial.o ${OBJECTDIR}/_ext/1803043316/timers.o ${OBJECTDIR}/_ext/1156796188/tape_sensor.o ${OBJECTDIR}/_ext/1156796188/beacon_detector.o ${OBJECTDIR}/_ext/1156796188/drive_motor.o ${OBJECTDIR}/_ext/1156796188/gate_servo.o ${OBJECTDIR}/_ext/1156796188/bumper_switches.o

# Source Files
SOURCEFILES=/Users/aborjigin/ece118-final-repo/ECE118/src/AD.c /Users/aborjigin/ece118-final-repo/ECE118/src/BOARD.c /Users/aborjigin/ece118-final-repo/ECE118/src/ES_CheckEvents.c /Users/aborjigin/ece118-final-repo/ECE118/src/ES_Framework.c /Users/aborjigin/ece118-final-repo/ECE118/src/ES_KeyboardInput.c /Users/aborjigin/ece118-final-repo/ECE118/src/ES_PostList.c /Users/aborjigin/ece118-final-repo/ECE118/src/ES_Queue.c /Users/aborjigin/ece118-final-repo/ECE118/src/ES_TattleTale.c /Users/aborjigin/ece118-final-repo/ECE118/src/ES_Timers.c /Users/aborjigin/ece118-final-repo/ECE118/src/IO_Ports.c /Users/aborjigin/ece118-final-repo/ECE118/src/LED.c /Users/aborjigin/ece118-final-repo/ECE118/src/pwm.c /Users/aborjigin/ece118-final-repo/ECE118/src/RC_Servo.c /Users/aborjigin/ece118-final-repo/ECE118/src/roach.c /Users/aborjigin/ece118-final-repo/ECE118/src/serial.c /Users/aborjigin/ece118-final-repo/ECE118/src/timers.c /Users/aborjigin/ece118-final-repo/component_test.X/tape_sensor.c /Users/aborjigin/ece118-final-repo/component_test.X/beacon_detector.c /Users/aborjigin/ece118-final-repo/component_test.X/drive_motor.c /Users/aborjigin/ece118-final-repo/component_test.X/gate_servo.c /Users/aborjigin/ece118-final-repo/component_test.X/bumper_switches.c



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

.build-conf:  ${BUILD_SUBPROJECTS}
ifneq ($(INFORMATION_MESSAGE), )
	@echo $(INFORMATION_MESSAGE)
endif
	${MAKE}  -f nbproject/Makefile-default.mk ${DISTDIR}/component_test.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}

MP_PROCESSOR_OPTION=32MX320F128H
MP_LINKER_FILE_OPTION=,--script="/Users/aborjigin/ece118-final-repo/ECE118/bootloader320.ld"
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
${OBJECTDIR}/_ext/1803043316/AD.o: /Users/aborjigin/ece118-final-repo/ECE118/src/AD.c  .generated_files/flags/default/e95977df42e9ede05a79208aa0b1a29a84c305c0 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/AD.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/AD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/AD.o.d" -o ${OBJECTDIR}/_ext/1803043316/AD.o /Users/aborjigin/ece118-final-repo/ECE118/src/AD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/BOARD.o: /Users/aborjigin/ece118-final-repo/ECE118/src/BOARD.c  .generated_files/flags/default/d36a7e826ae96c110f1f196497413ad55a4b6657 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/BOARD.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/BOARD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/BOARD.o.d" -o ${OBJECTDIR}/_ext/1803043316/BOARD.o /Users/aborjigin/ece118-final-repo/ECE118/src/BOARD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/ES_CheckEvents.o: /Users/aborjigin/ece118-final-repo/ECE118/src/ES_CheckEvents.c  .generated_files/flags/default/913a89b3472e412400d502656cf12af3255fd77 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_CheckEvents.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_CheckEvents.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/ES_CheckEvents.o.d" -o ${OBJECTDIR}/_ext/1803043316/ES_CheckEvents.o /Users/aborjigin/ece118-final-repo/ECE118/src/ES_CheckEvents.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/ES_Framework.o: /Users/aborjigin/ece118-final-repo/ECE118/src/ES_Framework.c  .generated_files/flags/default/890ce2d9470e05e047d4008e78b5ccf213e2657a .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_Framework.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_Framework.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/ES_Framework.o.d" -o ${OBJECTDIR}/_ext/1803043316/ES_Framework.o /Users/aborjigin/ece118-final-repo/ECE118/src/ES_Framework.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/ES_KeyboardInput.o: /Users/aborjigin/ece118-final-repo/ECE118/src/ES_KeyboardInput.c  .generated_files/flags/default/d27e493d2834ac53b1b3f4f98573f619adcecff7 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_KeyboardInput.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_KeyboardInput.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/ES_KeyboardInput.o.d" -o ${OBJECTDIR}/_ext/1803043316/ES_KeyboardInput.o /Users/aborjigin/ece118-final-repo/ECE118/src/ES_KeyboardInput.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/ES_PostList.o: /Users/aborjigin/ece118-final-repo/ECE118/src/ES_PostList.c  .generated_files/flags/default/d777655be217dcc678431759f9bae621278efafd .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_PostList.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_PostList.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/ES_PostList.o.d" -o ${OBJECTDIR}/_ext/1803043316/ES_PostList.o /Users/aborjigin/ece118-final-repo/ECE118/src/ES_PostList.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/ES_Queue.o: /Users/aborjigin/ece118-final-repo/ECE118/src/ES_Queue.c  .generated_files/flags/default/5b862cdd640cab4277f78be2bb51b715361e5f67 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_Queue.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_Queue.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/ES_Queue.o.d" -o ${OBJECTDIR}/_ext/1803043316/ES_Queue.o /Users/aborjigin/ece118-final-repo/ECE118/src/ES_Queue.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/ES_TattleTale.o: /Users/aborjigin/ece118-final-repo/ECE118/src/ES_TattleTale.c  .generated_files/flags/default/3f027388078eb6cdc847375241e39ccadc619be5 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_TattleTale.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_TattleTale.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/ES_TattleTale.o.d" -o ${OBJECTDIR}/_ext/1803043316/ES_TattleTale.o /Users/aborjigin/ece118-final-repo/ECE118/src/ES_TattleTale.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/ES_Timers.o: /Users/aborjigin/ece118-final-repo/ECE118/src/ES_Timers.c  .generated_files/flags/default/e5be8bbbbe083424dfb2e7b7008eaac8b12faa00 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_Timers.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_Timers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/ES_Timers.o.d" -o ${OBJECTDIR}/_ext/1803043316/ES_Timers.o /Users/aborjigin/ece118-final-repo/ECE118/src/ES_Timers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/IO_Ports.o: /Users/aborjigin/ece118-final-repo/ECE118/src/IO_Ports.c  .generated_files/flags/default/4dba5e0b3a1c92fd6cec4ad22230f0f78a79a52a .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/IO_Ports.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/IO_Ports.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/IO_Ports.o.d" -o ${OBJECTDIR}/_ext/1803043316/IO_Ports.o /Users/aborjigin/ece118-final-repo/ECE118/src/IO_Ports.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/LED.o: /Users/aborjigin/ece118-final-repo/ECE118/src/LED.c  .generated_files/flags/default/15470c80339b0f2fc310e3687ed7e53c0ba421f5 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/LED.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/LED.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/LED.o.d" -o ${OBJECTDIR}/_ext/1803043316/LED.o /Users/aborjigin/ece118-final-repo/ECE118/src/LED.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/pwm.o: /Users/aborjigin/ece118-final-repo/ECE118/src/pwm.c  .generated_files/flags/default/3d13f99f9bd08dab20a034505e40333ba245531 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/pwm.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/pwm.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/pwm.o.d" -o ${OBJECTDIR}/_ext/1803043316/pwm.o /Users/aborjigin/ece118-final-repo/ECE118/src/pwm.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/RC_Servo.o: /Users/aborjigin/ece118-final-repo/ECE118/src/RC_Servo.c  .generated_files/flags/default/9e842cc7018c1cea74e6ebd66ae0656ea15a4dff .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/RC_Servo.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/RC_Servo.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/RC_Servo.o.d" -o ${OBJECTDIR}/_ext/1803043316/RC_Servo.o /Users/aborjigin/ece118-final-repo/ECE118/src/RC_Servo.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/roach.o: /Users/aborjigin/ece118-final-repo/ECE118/src/roach.c  .generated_files/flags/default/cdb1f360ef2c51f9f1e302a3bb02eafa164fcb66 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/roach.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/roach.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/roach.o.d" -o ${OBJECTDIR}/_ext/1803043316/roach.o /Users/aborjigin/ece118-final-repo/ECE118/src/roach.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/serial.o: /Users/aborjigin/ece118-final-repo/ECE118/src/serial.c  .generated_files/flags/default/d983721971185488e01a084d11a4d0ed882b381 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/serial.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/serial.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/serial.o.d" -o ${OBJECTDIR}/_ext/1803043316/serial.o /Users/aborjigin/ece118-final-repo/ECE118/src/serial.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/timers.o: /Users/aborjigin/ece118-final-repo/ECE118/src/timers.c  .generated_files/flags/default/98e7fd1643556112695e47c64b15c1ee6dc16a73 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/timers.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/timers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/timers.o.d" -o ${OBJECTDIR}/_ext/1803043316/timers.o /Users/aborjigin/ece118-final-repo/ECE118/src/timers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/tape_sensor.o: /Users/aborjigin/ece118-final-repo/component_test.X/tape_sensor.c  .generated_files/flags/default/3bca7f8d374a30b0b65bcea87e763a6801bb52f3 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/tape_sensor.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/tape_sensor.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/tape_sensor.o.d" -o ${OBJECTDIR}/_ext/1156796188/tape_sensor.o /Users/aborjigin/ece118-final-repo/component_test.X/tape_sensor.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/beacon_detector.o: /Users/aborjigin/ece118-final-repo/component_test.X/beacon_detector.c  .generated_files/flags/default/df7521a037602fb05c44eeff4453f36ebfe9bed2 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/beacon_detector.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/beacon_detector.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/beacon_detector.o.d" -o ${OBJECTDIR}/_ext/1156796188/beacon_detector.o /Users/aborjigin/ece118-final-repo/component_test.X/beacon_detector.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/drive_motor.o: /Users/aborjigin/ece118-final-repo/component_test.X/drive_motor.c  .generated_files/flags/default/c829eca16084e971e31837d08bb7687fff7f0253 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/drive_motor.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/drive_motor.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/drive_motor.o.d" -o ${OBJECTDIR}/_ext/1156796188/drive_motor.o /Users/aborjigin/ece118-final-repo/component_test.X/drive_motor.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/gate_servo.o: /Users/aborjigin/ece118-final-repo/component_test.X/gate_servo.c  .generated_files/flags/default/c9c79f5d38475ea72bffc9bba44eabdd76a62b49 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/gate_servo.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/gate_servo.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/gate_servo.o.d" -o ${OBJECTDIR}/_ext/1156796188/gate_servo.o /Users/aborjigin/ece118-final-repo/component_test.X/gate_servo.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/bumper_switches.o: /Users/aborjigin/ece118-final-repo/component_test.X/bumper_switches.c  .generated_files/flags/default/c3773a419177acebcf36a8fb38083fda03d3a733 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/bumper_switches.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/bumper_switches.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/bumper_switches.o.d" -o ${OBJECTDIR}/_ext/1156796188/bumper_switches.o /Users/aborjigin/ece118-final-repo/component_test.X/bumper_switches.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
else
${OBJECTDIR}/_ext/1803043316/AD.o: /Users/aborjigin/ece118-final-repo/ECE118/src/AD.c  .generated_files/flags/default/c54ad8f8c4837f4788910d47238231daa886e575 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/AD.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/AD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/AD.o.d" -o ${OBJECTDIR}/_ext/1803043316/AD.o /Users/aborjigin/ece118-final-repo/ECE118/src/AD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/BOARD.o: /Users/aborjigin/ece118-final-repo/ECE118/src/BOARD.c  .generated_files/flags/default/3f7ffef8af93e1275784b2f2142c201d46474e6e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/BOARD.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/BOARD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/BOARD.o.d" -o ${OBJECTDIR}/_ext/1803043316/BOARD.o /Users/aborjigin/ece118-final-repo/ECE118/src/BOARD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/ES_CheckEvents.o: /Users/aborjigin/ece118-final-repo/ECE118/src/ES_CheckEvents.c  .generated_files/flags/default/8e3e6018fc3c51640a059ca57cc636b3d88bd855 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_CheckEvents.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_CheckEvents.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/ES_CheckEvents.o.d" -o ${OBJECTDIR}/_ext/1803043316/ES_CheckEvents.o /Users/aborjigin/ece118-final-repo/ECE118/src/ES_CheckEvents.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/ES_Framework.o: /Users/aborjigin/ece118-final-repo/ECE118/src/ES_Framework.c  .generated_files/flags/default/358628ed172f826a473fa8e2b879289c0afb3b83 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_Framework.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_Framework.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/ES_Framework.o.d" -o ${OBJECTDIR}/_ext/1803043316/ES_Framework.o /Users/aborjigin/ece118-final-repo/ECE118/src/ES_Framework.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/ES_KeyboardInput.o: /Users/aborjigin/ece118-final-repo/ECE118/src/ES_KeyboardInput.c  .generated_files/flags/default/46c84752a818fa5f0f23c7f92476cb3f799fccbd .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_KeyboardInput.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_KeyboardInput.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/ES_KeyboardInput.o.d" -o ${OBJECTDIR}/_ext/1803043316/ES_KeyboardInput.o /Users/aborjigin/ece118-final-repo/ECE118/src/ES_KeyboardInput.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/ES_PostList.o: /Users/aborjigin/ece118-final-repo/ECE118/src/ES_PostList.c  .generated_files/flags/default/323b8ad04fa41cf94586dd4d4968a73e5168e91f .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_PostList.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_PostList.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/ES_PostList.o.d" -o ${OBJECTDIR}/_ext/1803043316/ES_PostList.o /Users/aborjigin/ece118-final-repo/ECE118/src/ES_PostList.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/ES_Queue.o: /Users/aborjigin/ece118-final-repo/ECE118/src/ES_Queue.c  .generated_files/flags/default/de19dcc3c22a96b0315ba9d95d39a6d7fda3fda7 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_Queue.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_Queue.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/ES_Queue.o.d" -o ${OBJECTDIR}/_ext/1803043316/ES_Queue.o /Users/aborjigin/ece118-final-repo/ECE118/src/ES_Queue.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/ES_TattleTale.o: /Users/aborjigin/ece118-final-repo/ECE118/src/ES_TattleTale.c  .generated_files/flags/default/409fb628629a74f3543b1e2e48c39eb625d08f0e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_TattleTale.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_TattleTale.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/ES_TattleTale.o.d" -o ${OBJECTDIR}/_ext/1803043316/ES_TattleTale.o /Users/aborjigin/ece118-final-repo/ECE118/src/ES_TattleTale.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/ES_Timers.o: /Users/aborjigin/ece118-final-repo/ECE118/src/ES_Timers.c  .generated_files/flags/default/481c9d5e7dd0ff773c879f088a761f28a88b56ad .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_Timers.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/ES_Timers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/ES_Timers.o.d" -o ${OBJECTDIR}/_ext/1803043316/ES_Timers.o /Users/aborjigin/ece118-final-repo/ECE118/src/ES_Timers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/IO_Ports.o: /Users/aborjigin/ece118-final-repo/ECE118/src/IO_Ports.c  .generated_files/flags/default/f59133ba5a9b02b3b832f2b7c7e07125faeccce0 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/IO_Ports.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/IO_Ports.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/IO_Ports.o.d" -o ${OBJECTDIR}/_ext/1803043316/IO_Ports.o /Users/aborjigin/ece118-final-repo/ECE118/src/IO_Ports.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/LED.o: /Users/aborjigin/ece118-final-repo/ECE118/src/LED.c  .generated_files/flags/default/e101b0bb194acf72d7536e808c3817138e0ee09 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/LED.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/LED.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/LED.o.d" -o ${OBJECTDIR}/_ext/1803043316/LED.o /Users/aborjigin/ece118-final-repo/ECE118/src/LED.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/pwm.o: /Users/aborjigin/ece118-final-repo/ECE118/src/pwm.c  .generated_files/flags/default/b1f2f79687cc7a1540d8790077c18cf71129303e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/pwm.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/pwm.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/pwm.o.d" -o ${OBJECTDIR}/_ext/1803043316/pwm.o /Users/aborjigin/ece118-final-repo/ECE118/src/pwm.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/RC_Servo.o: /Users/aborjigin/ece118-final-repo/ECE118/src/RC_Servo.c  .generated_files/flags/default/98ee3b35641489877445ffde71bad719d34c9818 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/RC_Servo.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/RC_Servo.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/RC_Servo.o.d" -o ${OBJECTDIR}/_ext/1803043316/RC_Servo.o /Users/aborjigin/ece118-final-repo/ECE118/src/RC_Servo.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/roach.o: /Users/aborjigin/ece118-final-repo/ECE118/src/roach.c  .generated_files/flags/default/3ab879e47b12dba82e952aeaef2c61e4337fd5e3 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/roach.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/roach.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/roach.o.d" -o ${OBJECTDIR}/_ext/1803043316/roach.o /Users/aborjigin/ece118-final-repo/ECE118/src/roach.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/serial.o: /Users/aborjigin/ece118-final-repo/ECE118/src/serial.c  .generated_files/flags/default/daeae7e579549f96df47384c0a6ad3bb0cbd4987 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/serial.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/serial.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/serial.o.d" -o ${OBJECTDIR}/_ext/1803043316/serial.o /Users/aborjigin/ece118-final-repo/ECE118/src/serial.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/timers.o: /Users/aborjigin/ece118-final-repo/ECE118/src/timers.c  .generated_files/flags/default/91deb1b2e48f52b3d27ea170a1fbde1e77c550e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/timers.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/timers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/timers.o.d" -o ${OBJECTDIR}/_ext/1803043316/timers.o /Users/aborjigin/ece118-final-repo/ECE118/src/timers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/tape_sensor.o: /Users/aborjigin/ece118-final-repo/component_test.X/tape_sensor.c  .generated_files/flags/default/807bd5dcfb9e96fd4d1e6cd155be1956284ce09b .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/tape_sensor.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/tape_sensor.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/tape_sensor.o.d" -o ${OBJECTDIR}/_ext/1156796188/tape_sensor.o /Users/aborjigin/ece118-final-repo/component_test.X/tape_sensor.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/beacon_detector.o: /Users/aborjigin/ece118-final-repo/component_test.X/beacon_detector.c  .generated_files/flags/default/5de6515ecea1e8a4035d8155084acfc6b7f80900 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/beacon_detector.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/beacon_detector.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/beacon_detector.o.d" -o ${OBJECTDIR}/_ext/1156796188/beacon_detector.o /Users/aborjigin/ece118-final-repo/component_test.X/beacon_detector.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/drive_motor.o: /Users/aborjigin/ece118-final-repo/component_test.X/drive_motor.c  .generated_files/flags/default/f2d497c49c1b49e4d862dc4f3fdbee0ed49b2a6c .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/drive_motor.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/drive_motor.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/drive_motor.o.d" -o ${OBJECTDIR}/_ext/1156796188/drive_motor.o /Users/aborjigin/ece118-final-repo/component_test.X/drive_motor.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/gate_servo.o: /Users/aborjigin/ece118-final-repo/component_test.X/gate_servo.c  .generated_files/flags/default/1ac1045cb3dd75b1dff7b0322695ba8c2cbfe8a9 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/gate_servo.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/gate_servo.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/gate_servo.o.d" -o ${OBJECTDIR}/_ext/1156796188/gate_servo.o /Users/aborjigin/ece118-final-repo/component_test.X/gate_servo.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/bumper_switches.o: /Users/aborjigin/ece118-final-repo/component_test.X/bumper_switches.c  .generated_files/flags/default/81965361f5d3d8480eb20e6e2389cdc81c775a80 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/bumper_switches.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/bumper_switches.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/bumper_switches.o.d" -o ${OBJECTDIR}/_ext/1156796188/bumper_switches.o /Users/aborjigin/ece118-final-repo/component_test.X/bumper_switches.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: compileCPP
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: link
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
${DISTDIR}/component_test.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk    /Users/aborjigin/ece118-final-repo/ECE118/bootloader320.ld
	@${MKDIR} ${DISTDIR} 
	${MP_CC} $(MP_EXTRA_LD_PRE) -g -mdebugger -D__MPLAB_DEBUGGER_SIMULATOR=1 -mprocessor=$(MP_PROCESSOR_OPTION)  -o ${DISTDIR}/component_test.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX} ${OBJECTFILES_QUOTED_IF_SPACED}          -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)      -Wl,--defsym=__MPLAB_BUILD=1$(MP_EXTRA_LD_POST)$(MP_LINKER_FILE_OPTION),--defsym=__MPLAB_DEBUG=1,--defsym=__DEBUG=1,-D=__DEBUG_D,--defsym=__MPLAB_DEBUGGER_SIMULATOR=1,--no-code-in-dinit,--no-dinit-in-serial-mem,-Map="${DISTDIR}/${PROJECTNAME}.${IMAGE_TYPE}.map",--memorysummary,${DISTDIR}/memoryfile.xml -mdfp="${DFP_DIR}"
	
else
${DISTDIR}/component_test.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk   /Users/aborjigin/ece118-final-repo/ECE118/bootloader320.ld
	@${MKDIR} ${DISTDIR} 
	${MP_CC} $(MP_EXTRA_LD_PRE)  -mprocessor=$(MP_PROCESSOR_OPTION)  -o ${DISTDIR}/component_test.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX} ${OBJECTFILES_QUOTED_IF_SPACED}          -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -Wl,--defsym=__MPLAB_BUILD=1$(MP_EXTRA_LD_POST)$(MP_LINKER_FILE_OPTION),--no-code-in-dinit,--no-dinit-in-serial-mem,-Map="${DISTDIR}/${PROJECTNAME}.${IMAGE_TYPE}.map",--memorysummary,${DISTDIR}/memoryfile.xml -mdfp="${DFP_DIR}"
	${MP_CC_DIR}/xc32-bin2hex ${DISTDIR}/component_test.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX} 
endif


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
