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
SOURCEFILES_QUOTED_IF_SPACED=/Users/aborjigin/ece118-final-repo/ECE118/src/AD.c /Users/aborjigin/ece118-final-repo/ECE118/src/BOARD.c /Users/aborjigin/ece118-final-repo/ECE118/src/IO_Ports.c /Users/aborjigin/ece118-final-repo/ECE118/src/LED.c /Users/aborjigin/ece118-final-repo/ECE118/src/pwm.c /Users/aborjigin/ece118-final-repo/ECE118/src/RC_Servo.c /Users/aborjigin/ece118-final-repo/ECE118/src/roach.c /Users/aborjigin/ece118-final-repo/ECE118/src/serial.c /Users/aborjigin/ece118-final-repo/ECE118/src/timers.c /Users/aborjigin/ece118-final-repo/component_test.X/tape_sensor.c /Users/aborjigin/ece118-final-repo/component_test.X/beacon_detector.c /Users/aborjigin/ece118-final-repo/component_test.X/drive_motor.c /Users/aborjigin/ece118-final-repo/component_test.X/gate_servo.c /Users/aborjigin/ece118-final-repo/component_test.X/bumper_switches.c /Users/aborjigin/ece118-final-repo/component_test.X/flywheel.c /Users/aborjigin/ece118-final-repo/component_test.X/track_wire.c

# Object Files Quoted if spaced
OBJECTFILES_QUOTED_IF_SPACED=${OBJECTDIR}/_ext/1803043316/AD.o ${OBJECTDIR}/_ext/1803043316/BOARD.o ${OBJECTDIR}/_ext/1803043316/IO_Ports.o ${OBJECTDIR}/_ext/1803043316/LED.o ${OBJECTDIR}/_ext/1803043316/pwm.o ${OBJECTDIR}/_ext/1803043316/RC_Servo.o ${OBJECTDIR}/_ext/1803043316/roach.o ${OBJECTDIR}/_ext/1803043316/serial.o ${OBJECTDIR}/_ext/1803043316/timers.o ${OBJECTDIR}/_ext/1156796188/tape_sensor.o ${OBJECTDIR}/_ext/1156796188/beacon_detector.o ${OBJECTDIR}/_ext/1156796188/drive_motor.o ${OBJECTDIR}/_ext/1156796188/gate_servo.o ${OBJECTDIR}/_ext/1156796188/bumper_switches.o ${OBJECTDIR}/_ext/1156796188/flywheel.o ${OBJECTDIR}/_ext/1156796188/track_wire.o
POSSIBLE_DEPFILES=${OBJECTDIR}/_ext/1803043316/AD.o.d ${OBJECTDIR}/_ext/1803043316/BOARD.o.d ${OBJECTDIR}/_ext/1803043316/IO_Ports.o.d ${OBJECTDIR}/_ext/1803043316/LED.o.d ${OBJECTDIR}/_ext/1803043316/pwm.o.d ${OBJECTDIR}/_ext/1803043316/RC_Servo.o.d ${OBJECTDIR}/_ext/1803043316/roach.o.d ${OBJECTDIR}/_ext/1803043316/serial.o.d ${OBJECTDIR}/_ext/1803043316/timers.o.d ${OBJECTDIR}/_ext/1156796188/tape_sensor.o.d ${OBJECTDIR}/_ext/1156796188/beacon_detector.o.d ${OBJECTDIR}/_ext/1156796188/drive_motor.o.d ${OBJECTDIR}/_ext/1156796188/gate_servo.o.d ${OBJECTDIR}/_ext/1156796188/bumper_switches.o.d ${OBJECTDIR}/_ext/1156796188/flywheel.o.d ${OBJECTDIR}/_ext/1156796188/track_wire.o.d

# Object Files
OBJECTFILES=${OBJECTDIR}/_ext/1803043316/AD.o ${OBJECTDIR}/_ext/1803043316/BOARD.o ${OBJECTDIR}/_ext/1803043316/IO_Ports.o ${OBJECTDIR}/_ext/1803043316/LED.o ${OBJECTDIR}/_ext/1803043316/pwm.o ${OBJECTDIR}/_ext/1803043316/RC_Servo.o ${OBJECTDIR}/_ext/1803043316/roach.o ${OBJECTDIR}/_ext/1803043316/serial.o ${OBJECTDIR}/_ext/1803043316/timers.o ${OBJECTDIR}/_ext/1156796188/tape_sensor.o ${OBJECTDIR}/_ext/1156796188/beacon_detector.o ${OBJECTDIR}/_ext/1156796188/drive_motor.o ${OBJECTDIR}/_ext/1156796188/gate_servo.o ${OBJECTDIR}/_ext/1156796188/bumper_switches.o ${OBJECTDIR}/_ext/1156796188/flywheel.o ${OBJECTDIR}/_ext/1156796188/track_wire.o

# Source Files
SOURCEFILES=/Users/aborjigin/ece118-final-repo/ECE118/src/AD.c /Users/aborjigin/ece118-final-repo/ECE118/src/BOARD.c /Users/aborjigin/ece118-final-repo/ECE118/src/IO_Ports.c /Users/aborjigin/ece118-final-repo/ECE118/src/LED.c /Users/aborjigin/ece118-final-repo/ECE118/src/pwm.c /Users/aborjigin/ece118-final-repo/ECE118/src/RC_Servo.c /Users/aborjigin/ece118-final-repo/ECE118/src/roach.c /Users/aborjigin/ece118-final-repo/ECE118/src/serial.c /Users/aborjigin/ece118-final-repo/ECE118/src/timers.c /Users/aborjigin/ece118-final-repo/component_test.X/tape_sensor.c /Users/aborjigin/ece118-final-repo/component_test.X/beacon_detector.c /Users/aborjigin/ece118-final-repo/component_test.X/drive_motor.c /Users/aborjigin/ece118-final-repo/component_test.X/gate_servo.c /Users/aborjigin/ece118-final-repo/component_test.X/bumper_switches.c /Users/aborjigin/ece118-final-repo/component_test.X/flywheel.c /Users/aborjigin/ece118-final-repo/component_test.X/track_wire.c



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
${OBJECTDIR}/_ext/1803043316/AD.o: /Users/aborjigin/ece118-final-repo/ECE118/src/AD.c  .generated_files/flags/default/cdc3f91a8895d57b268d2d8c5b7a7612815b404a .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/AD.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/AD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/AD.o.d" -o ${OBJECTDIR}/_ext/1803043316/AD.o /Users/aborjigin/ece118-final-repo/ECE118/src/AD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/BOARD.o: /Users/aborjigin/ece118-final-repo/ECE118/src/BOARD.c  .generated_files/flags/default/9e1832235b066e09932df6c6d6348a2a1aaf2d8d .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/BOARD.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/BOARD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/BOARD.o.d" -o ${OBJECTDIR}/_ext/1803043316/BOARD.o /Users/aborjigin/ece118-final-repo/ECE118/src/BOARD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/IO_Ports.o: /Users/aborjigin/ece118-final-repo/ECE118/src/IO_Ports.c  .generated_files/flags/default/acd4b0e8d609ae8661610449493c4424b7ab4b6a .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/IO_Ports.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/IO_Ports.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/IO_Ports.o.d" -o ${OBJECTDIR}/_ext/1803043316/IO_Ports.o /Users/aborjigin/ece118-final-repo/ECE118/src/IO_Ports.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/LED.o: /Users/aborjigin/ece118-final-repo/ECE118/src/LED.c  .generated_files/flags/default/cea2a2d46181b8f436036bd7f111f06f4f2bc87f .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/LED.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/LED.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/LED.o.d" -o ${OBJECTDIR}/_ext/1803043316/LED.o /Users/aborjigin/ece118-final-repo/ECE118/src/LED.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/pwm.o: /Users/aborjigin/ece118-final-repo/ECE118/src/pwm.c  .generated_files/flags/default/6fd906fd66de4c7fabd858efb32a2be68905b4c4 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/pwm.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/pwm.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/pwm.o.d" -o ${OBJECTDIR}/_ext/1803043316/pwm.o /Users/aborjigin/ece118-final-repo/ECE118/src/pwm.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/RC_Servo.o: /Users/aborjigin/ece118-final-repo/ECE118/src/RC_Servo.c  .generated_files/flags/default/27f18736d354dbb1fea732e40c1488939a82331e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/RC_Servo.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/RC_Servo.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/RC_Servo.o.d" -o ${OBJECTDIR}/_ext/1803043316/RC_Servo.o /Users/aborjigin/ece118-final-repo/ECE118/src/RC_Servo.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/roach.o: /Users/aborjigin/ece118-final-repo/ECE118/src/roach.c  .generated_files/flags/default/2da9c7c09236b53408e80e026a55442622b7fe24 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/roach.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/roach.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/roach.o.d" -o ${OBJECTDIR}/_ext/1803043316/roach.o /Users/aborjigin/ece118-final-repo/ECE118/src/roach.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/serial.o: /Users/aborjigin/ece118-final-repo/ECE118/src/serial.c  .generated_files/flags/default/c21e838c8d7fc7956440d03bd25d9bb2ea9d7c77 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/serial.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/serial.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/serial.o.d" -o ${OBJECTDIR}/_ext/1803043316/serial.o /Users/aborjigin/ece118-final-repo/ECE118/src/serial.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/timers.o: /Users/aborjigin/ece118-final-repo/ECE118/src/timers.c  .generated_files/flags/default/2a52290c2e82862594df1d03614d6fa316770933 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/timers.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/timers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/timers.o.d" -o ${OBJECTDIR}/_ext/1803043316/timers.o /Users/aborjigin/ece118-final-repo/ECE118/src/timers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/tape_sensor.o: /Users/aborjigin/ece118-final-repo/component_test.X/tape_sensor.c  .generated_files/flags/default/3fddb1fa630bafc06f89fdc3acd06039dc74c439 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/tape_sensor.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/tape_sensor.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/tape_sensor.o.d" -o ${OBJECTDIR}/_ext/1156796188/tape_sensor.o /Users/aborjigin/ece118-final-repo/component_test.X/tape_sensor.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/beacon_detector.o: /Users/aborjigin/ece118-final-repo/component_test.X/beacon_detector.c  .generated_files/flags/default/58449a707c79458584400eb41c1457889a043fa .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/beacon_detector.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/beacon_detector.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/beacon_detector.o.d" -o ${OBJECTDIR}/_ext/1156796188/beacon_detector.o /Users/aborjigin/ece118-final-repo/component_test.X/beacon_detector.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/drive_motor.o: /Users/aborjigin/ece118-final-repo/component_test.X/drive_motor.c  .generated_files/flags/default/65c0190450e005f34742360ed90282fc19f93ae6 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/drive_motor.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/drive_motor.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/drive_motor.o.d" -o ${OBJECTDIR}/_ext/1156796188/drive_motor.o /Users/aborjigin/ece118-final-repo/component_test.X/drive_motor.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/gate_servo.o: /Users/aborjigin/ece118-final-repo/component_test.X/gate_servo.c  .generated_files/flags/default/bde0e60aa4ca09e699a47004b44f5152e9907a35 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/gate_servo.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/gate_servo.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/gate_servo.o.d" -o ${OBJECTDIR}/_ext/1156796188/gate_servo.o /Users/aborjigin/ece118-final-repo/component_test.X/gate_servo.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/bumper_switches.o: /Users/aborjigin/ece118-final-repo/component_test.X/bumper_switches.c  .generated_files/flags/default/fa891c58bca9355eed0bcc205a6157adece8c59e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/bumper_switches.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/bumper_switches.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/bumper_switches.o.d" -o ${OBJECTDIR}/_ext/1156796188/bumper_switches.o /Users/aborjigin/ece118-final-repo/component_test.X/bumper_switches.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/flywheel.o: /Users/aborjigin/ece118-final-repo/component_test.X/flywheel.c  .generated_files/flags/default/dc7e7a5edaa574309a4cf3329d9f004c6feebe71 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/flywheel.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/flywheel.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/flywheel.o.d" -o ${OBJECTDIR}/_ext/1156796188/flywheel.o /Users/aborjigin/ece118-final-repo/component_test.X/flywheel.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/track_wire.o: /Users/aborjigin/ece118-final-repo/component_test.X/track_wire.c  .generated_files/flags/default/7dfb403f9c8ff7a001055b60d7b3cb7089308be8 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/track_wire.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/track_wire.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/track_wire.o.d" -o ${OBJECTDIR}/_ext/1156796188/track_wire.o /Users/aborjigin/ece118-final-repo/component_test.X/track_wire.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
else
${OBJECTDIR}/_ext/1803043316/AD.o: /Users/aborjigin/ece118-final-repo/ECE118/src/AD.c  .generated_files/flags/default/8e169a8b9cce2732560031a66aee4778b38e3a70 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/AD.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/AD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/AD.o.d" -o ${OBJECTDIR}/_ext/1803043316/AD.o /Users/aborjigin/ece118-final-repo/ECE118/src/AD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/BOARD.o: /Users/aborjigin/ece118-final-repo/ECE118/src/BOARD.c  .generated_files/flags/default/ad8c928afcc0023f3914de753038feafd38a29ac .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/BOARD.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/BOARD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/BOARD.o.d" -o ${OBJECTDIR}/_ext/1803043316/BOARD.o /Users/aborjigin/ece118-final-repo/ECE118/src/BOARD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/IO_Ports.o: /Users/aborjigin/ece118-final-repo/ECE118/src/IO_Ports.c  .generated_files/flags/default/9716ab992f5f370ddc93e1cb2f065b94e994e08d .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/IO_Ports.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/IO_Ports.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/IO_Ports.o.d" -o ${OBJECTDIR}/_ext/1803043316/IO_Ports.o /Users/aborjigin/ece118-final-repo/ECE118/src/IO_Ports.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/LED.o: /Users/aborjigin/ece118-final-repo/ECE118/src/LED.c  .generated_files/flags/default/94283d95db0ea6aea00ffec424a69fbccb96baf8 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/LED.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/LED.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/LED.o.d" -o ${OBJECTDIR}/_ext/1803043316/LED.o /Users/aborjigin/ece118-final-repo/ECE118/src/LED.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/pwm.o: /Users/aborjigin/ece118-final-repo/ECE118/src/pwm.c  .generated_files/flags/default/54ef08f068ccc37bc136ac26785606953d9e3fa3 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/pwm.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/pwm.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/pwm.o.d" -o ${OBJECTDIR}/_ext/1803043316/pwm.o /Users/aborjigin/ece118-final-repo/ECE118/src/pwm.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/RC_Servo.o: /Users/aborjigin/ece118-final-repo/ECE118/src/RC_Servo.c  .generated_files/flags/default/68cd8bf415fcefa0b713f04e8af749fb525d0a9e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/RC_Servo.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/RC_Servo.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/RC_Servo.o.d" -o ${OBJECTDIR}/_ext/1803043316/RC_Servo.o /Users/aborjigin/ece118-final-repo/ECE118/src/RC_Servo.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/roach.o: /Users/aborjigin/ece118-final-repo/ECE118/src/roach.c  .generated_files/flags/default/4a8af0c25d1777bca5d264a9c649ef9d4b9b242f .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/roach.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/roach.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/roach.o.d" -o ${OBJECTDIR}/_ext/1803043316/roach.o /Users/aborjigin/ece118-final-repo/ECE118/src/roach.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/serial.o: /Users/aborjigin/ece118-final-repo/ECE118/src/serial.c  .generated_files/flags/default/de02bf4854cb54c793f3376e843da17a180820b1 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/serial.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/serial.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/serial.o.d" -o ${OBJECTDIR}/_ext/1803043316/serial.o /Users/aborjigin/ece118-final-repo/ECE118/src/serial.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1803043316/timers.o: /Users/aborjigin/ece118-final-repo/ECE118/src/timers.c  .generated_files/flags/default/2bbec4a81f7b26dda155d0c763a87b4e3ad83183 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1803043316" 
	@${RM} ${OBJECTDIR}/_ext/1803043316/timers.o.d 
	@${RM} ${OBJECTDIR}/_ext/1803043316/timers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1803043316/timers.o.d" -o ${OBJECTDIR}/_ext/1803043316/timers.o /Users/aborjigin/ece118-final-repo/ECE118/src/timers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/tape_sensor.o: /Users/aborjigin/ece118-final-repo/component_test.X/tape_sensor.c  .generated_files/flags/default/27d9ea007b8498ff884a45e4e7247f30d6d08c27 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/tape_sensor.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/tape_sensor.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/tape_sensor.o.d" -o ${OBJECTDIR}/_ext/1156796188/tape_sensor.o /Users/aborjigin/ece118-final-repo/component_test.X/tape_sensor.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/beacon_detector.o: /Users/aborjigin/ece118-final-repo/component_test.X/beacon_detector.c  .generated_files/flags/default/6ed8aa70c6c9dad315c4e0aad8748a48399ad1e5 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/beacon_detector.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/beacon_detector.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/beacon_detector.o.d" -o ${OBJECTDIR}/_ext/1156796188/beacon_detector.o /Users/aborjigin/ece118-final-repo/component_test.X/beacon_detector.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/drive_motor.o: /Users/aborjigin/ece118-final-repo/component_test.X/drive_motor.c  .generated_files/flags/default/3e0ba11f03e0d01f4489e059dad4c5eda3e7a33b .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/drive_motor.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/drive_motor.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/drive_motor.o.d" -o ${OBJECTDIR}/_ext/1156796188/drive_motor.o /Users/aborjigin/ece118-final-repo/component_test.X/drive_motor.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/gate_servo.o: /Users/aborjigin/ece118-final-repo/component_test.X/gate_servo.c  .generated_files/flags/default/1cb6e358fc592834796e63879c2b96324d2d263f .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/gate_servo.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/gate_servo.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/gate_servo.o.d" -o ${OBJECTDIR}/_ext/1156796188/gate_servo.o /Users/aborjigin/ece118-final-repo/component_test.X/gate_servo.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/bumper_switches.o: /Users/aborjigin/ece118-final-repo/component_test.X/bumper_switches.c  .generated_files/flags/default/ac8a93e9e1db5ba4aeedb683b18e8c3fbd1451f4 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/bumper_switches.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/bumper_switches.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/bumper_switches.o.d" -o ${OBJECTDIR}/_ext/1156796188/bumper_switches.o /Users/aborjigin/ece118-final-repo/component_test.X/bumper_switches.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/flywheel.o: /Users/aborjigin/ece118-final-repo/component_test.X/flywheel.c  .generated_files/flags/default/42ecc529776319ec349a7b39276afef1fb47b698 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/flywheel.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/flywheel.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/flywheel.o.d" -o ${OBJECTDIR}/_ext/1156796188/flywheel.o /Users/aborjigin/ece118-final-repo/component_test.X/flywheel.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/_ext/1156796188/track_wire.o: /Users/aborjigin/ece118-final-repo/component_test.X/track_wire.c  .generated_files/flags/default/f5a8bc72b1d9f9febde73ea80bf3511456f30039 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/1156796188" 
	@${RM} ${OBJECTDIR}/_ext/1156796188/track_wire.o.d 
	@${RM} ${OBJECTDIR}/_ext/1156796188/track_wire.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -O0 -fno-common -I"../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/1156796188/track_wire.o.d" -o ${OBJECTDIR}/_ext/1156796188/track_wire.o /Users/aborjigin/ece118-final-repo/component_test.X/track_wire.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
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
