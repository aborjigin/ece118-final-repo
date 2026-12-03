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

.build-conf:  ${BUILD_SUBPROJECTS}
ifneq ($(INFORMATION_MESSAGE), )
	@echo $(INFORMATION_MESSAGE)
endif
	${MAKE}  -f nbproject/Makefile-default.mk ${DISTDIR}/SluggyPotter.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}

MP_PROCESSOR_OPTION=32MX320F128H
MP_LINKER_FILE_OPTION=,--script="../../ECE118/bootloader320.ld"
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
${OBJECTDIR}/SluggyMain.o: SluggyMain.c  .generated_files/flags/default/f680ee488610573d7d0153647b47ad4a3282a871 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyMain.o.d 
	@${RM} ${OBJECTDIR}/SluggyMain.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyMain.o.d" -o ${OBJECTDIR}/SluggyMain.o SluggyMain.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/SluggyHardware.o: SluggyHardware.c  .generated_files/flags/default/acdf66b844ebcc913f33b2fdc8a8188382ff3548 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyHardware.o.d 
	@${RM} ${OBJECTDIR}/SluggyHardware.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyHardware.o.d" -o ${OBJECTDIR}/SluggyHardware.o SluggyHardware.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/SluggyEventCheckers.o: SluggyEventCheckers.c  .generated_files/flags/default/a529032cc11cb8d992c79445aeac19d1a6b58699 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyEventCheckers.o.d 
	@${RM} ${OBJECTDIR}/SluggyEventCheckers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyEventCheckers.o.d" -o ${OBJECTDIR}/SluggyEventCheckers.o SluggyEventCheckers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/SensorService.o: SensorService.c  .generated_files/flags/default/a2917281544604b3a4e1d609494cd747c7ef301b .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SensorService.o.d 
	@${RM} ${OBJECTDIR}/SensorService.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SensorService.o.d" -o ${OBJECTDIR}/SensorService.o SensorService.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/CumulativeTestService.o: CumulativeTestService.c  .generated_files/flags/default/a317a66281ee6c28e2f2e9ef39242c2ea126904a .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/CumulativeTestService.o.d 
	@${RM} ${OBJECTDIR}/CumulativeTestService.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/CumulativeTestService.o.d" -o ${OBJECTDIR}/CumulativeTestService.o CumulativeTestService.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/MotorTestService.o: MotorTestService.c  .generated_files/flags/default/2cf0ce85b7973f110120f689ace6fc55a26eea4e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/MotorTestService.o.d 
	@${RM} ${OBJECTDIR}/MotorTestService.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/MotorTestService.o.d" -o ${OBJECTDIR}/MotorTestService.o MotorTestService.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/SluggyHSM.o: SluggyHSM.c  .generated_files/flags/default/7da67ad5ff962192ebce33f805d817ce0c8291f9 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyHSM.o.d 
	@${RM} ${OBJECTDIR}/SluggyHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyHSM.o.d" -o ${OBJECTDIR}/SluggyHSM.o SluggyHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/SubAvoidanceHSM.o: SubAvoidanceHSM.c  .generated_files/flags/default/56b935725fe76b627343977e0daece96d502da0 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubAvoidanceHSM.o.d 
	@${RM} ${OBJECTDIR}/SubAvoidanceHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubAvoidanceHSM.o.d" -o ${OBJECTDIR}/SubAvoidanceHSM.o SubAvoidanceHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/SubOpponentHSM.o: SubOpponentHSM.c  .generated_files/flags/default/7646a5d4014fd3f54cabbd574edae8802adea053 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubOpponentHSM.o.d 
	@${RM} ${OBJECTDIR}/SubOpponentHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubOpponentHSM.o.d" -o ${OBJECTDIR}/SubOpponentHSM.o SubOpponentHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/SubPerimeterHSM.o: SubPerimeterHSM.c  .generated_files/flags/default/5041418f0fe7bad15d49e325f1309c87769ffa06 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubPerimeterHSM.o.d 
	@${RM} ${OBJECTDIR}/SubPerimeterHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubPerimeterHSM.o.d" -o ${OBJECTDIR}/SubPerimeterHSM.o SubPerimeterHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/SubTowerHSM.o: SubTowerHSM.c  .generated_files/flags/default/54ba480871430b9ae3adbb35893760a162b1e8e6 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubTowerHSM.o.d 
	@${RM} ${OBJECTDIR}/SubTowerHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubTowerHSM.o.d" -o ${OBJECTDIR}/SubTowerHSM.o SubTowerHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/ES_Framework.o: ../../ECE118/src/ES_Framework.c  .generated_files/flags/default/5df12c4a71381c8216d18a649059218d86b43212 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Framework.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Framework.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_Framework.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_Framework.o ../../ECE118/src/ES_Framework.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o: ../../ECE118/src/ES_CheckEvents.c  .generated_files/flags/default/231ddb8636d3e2ab0bfd289362d84a91d8ad75e0 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o ../../ECE118/src/ES_CheckEvents.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/ES_Timers.o: ../../ECE118/src/ES_Timers.c  .generated_files/flags/default/ab2ec1eaf381f091df3c6f8ec0e27578c169e18e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Timers.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Timers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_Timers.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_Timers.o ../../ECE118/src/ES_Timers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/ES_Queue.o: ../../ECE118/src/ES_Queue.c  .generated_files/flags/default/e94588c22a49566ac959e144daf81b14bf81cc7a .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Queue.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Queue.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_Queue.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_Queue.o ../../ECE118/src/ES_Queue.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/ES_PostList.o: ../../ECE118/src/ES_PostList.c  .generated_files/flags/default/98d87efb124734fb0296cef9816548817cea261a .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_PostList.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_PostList.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_PostList.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_PostList.o ../../ECE118/src/ES_PostList.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o: ../../ECE118/src/ES_KeyboardInput.c  .generated_files/flags/default/8905eef41d83e3736ade013a304fd5389a2a67ff .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o ../../ECE118/src/ES_KeyboardInput.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/ES_TattleTale.o: ../../ECE118/src/ES_TattleTale.c  .generated_files/flags/default/eacab792a8dd4272e56e13a87693c2cdfb04d6c0 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_TattleTale.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o ../../ECE118/src/ES_TattleTale.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/BOARD.o: ../../ECE118/src/BOARD.c  .generated_files/flags/default/8912582a21d7b63c00d5b679de27e33441fb77e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/BOARD.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/BOARD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/BOARD.o.d" -o ${OBJECTDIR}/_ext/720413242/BOARD.o ../../ECE118/src/BOARD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/serial.o: ../../ECE118/src/serial.c  .generated_files/flags/default/723022c5f59ea41491ea2ff96b20434af8e4f0e7 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/serial.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/serial.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/serial.o.d" -o ${OBJECTDIR}/_ext/720413242/serial.o ../../ECE118/src/serial.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/AD.o: ../../ECE118/src/AD.c  .generated_files/flags/default/87085040139889c11cb8db6f5f5a4de7714ee2a3 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/AD.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/AD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/AD.o.d" -o ${OBJECTDIR}/_ext/720413242/AD.o ../../ECE118/src/AD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/IO_Ports.o: ../../ECE118/src/IO_Ports.c  .generated_files/flags/default/3d765dd9f12a7c37a921f104590b44afc30300e8 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/IO_Ports.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/IO_Ports.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/IO_Ports.o.d" -o ${OBJECTDIR}/_ext/720413242/IO_Ports.o ../../ECE118/src/IO_Ports.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/pwm.o: ../../ECE118/src/pwm.c  .generated_files/flags/default/67cb047abe83bda306213c32c534731fdc4951b6 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/pwm.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/pwm.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/pwm.o.d" -o ${OBJECTDIR}/_ext/720413242/pwm.o ../../ECE118/src/pwm.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/RC_Servo.o: ../../ECE118/src/RC_Servo.c  .generated_files/flags/default/421fc3b2aaec687e850763d4882d478ccf3bba88 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/RC_Servo.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/RC_Servo.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/RC_Servo.o.d" -o ${OBJECTDIR}/_ext/720413242/RC_Servo.o ../../ECE118/src/RC_Servo.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/LED.o: ../../ECE118/src/LED.c  .generated_files/flags/default/43be9ff7b28109616ac874fb8ec10d146efe2783 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/LED.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/LED.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_SIMULATOR=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/LED.o.d" -o ${OBJECTDIR}/_ext/720413242/LED.o ../../ECE118/src/LED.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
else
${OBJECTDIR}/SluggyMain.o: SluggyMain.c  .generated_files/flags/default/2cc7e8fd2589fcb35a5ad0c961f0d98d2bdd217f .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyMain.o.d 
	@${RM} ${OBJECTDIR}/SluggyMain.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyMain.o.d" -o ${OBJECTDIR}/SluggyMain.o SluggyMain.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/SluggyHardware.o: SluggyHardware.c  .generated_files/flags/default/d19baf6622ca1619c0e032266cba4cf25b6c74b3 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyHardware.o.d 
	@${RM} ${OBJECTDIR}/SluggyHardware.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyHardware.o.d" -o ${OBJECTDIR}/SluggyHardware.o SluggyHardware.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/SluggyEventCheckers.o: SluggyEventCheckers.c  .generated_files/flags/default/7172b926ba2260e286b05151360f558f880b501e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyEventCheckers.o.d 
	@${RM} ${OBJECTDIR}/SluggyEventCheckers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyEventCheckers.o.d" -o ${OBJECTDIR}/SluggyEventCheckers.o SluggyEventCheckers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/SensorService.o: SensorService.c  .generated_files/flags/default/29009bed9d8c8dd02889b009b178950904f3b3d7 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SensorService.o.d 
	@${RM} ${OBJECTDIR}/SensorService.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SensorService.o.d" -o ${OBJECTDIR}/SensorService.o SensorService.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/CumulativeTestService.o: CumulativeTestService.c  .generated_files/flags/default/4e855086ae0676b11d0140396e878a88957ed575 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/CumulativeTestService.o.d 
	@${RM} ${OBJECTDIR}/CumulativeTestService.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/CumulativeTestService.o.d" -o ${OBJECTDIR}/CumulativeTestService.o CumulativeTestService.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/MotorTestService.o: MotorTestService.c  .generated_files/flags/default/e0280ae774325da75a24c96345d0c37da87c0910 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/MotorTestService.o.d 
	@${RM} ${OBJECTDIR}/MotorTestService.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/MotorTestService.o.d" -o ${OBJECTDIR}/MotorTestService.o MotorTestService.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/SluggyHSM.o: SluggyHSM.c  .generated_files/flags/default/e1b98e5f411b145b38a88a0fe7e1f6e3a21d744e .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SluggyHSM.o.d 
	@${RM} ${OBJECTDIR}/SluggyHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SluggyHSM.o.d" -o ${OBJECTDIR}/SluggyHSM.o SluggyHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/SubAvoidanceHSM.o: SubAvoidanceHSM.c  .generated_files/flags/default/14c1a4d6f6ceaf04544d1078f742271e315e5285 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubAvoidanceHSM.o.d 
	@${RM} ${OBJECTDIR}/SubAvoidanceHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubAvoidanceHSM.o.d" -o ${OBJECTDIR}/SubAvoidanceHSM.o SubAvoidanceHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/SubOpponentHSM.o: SubOpponentHSM.c  .generated_files/flags/default/f3662eb209316b1c025929ecbc6e741a385d7f56 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubOpponentHSM.o.d 
	@${RM} ${OBJECTDIR}/SubOpponentHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubOpponentHSM.o.d" -o ${OBJECTDIR}/SubOpponentHSM.o SubOpponentHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/SubPerimeterHSM.o: SubPerimeterHSM.c  .generated_files/flags/default/2aae23e6e3c5d351af9d2d8af757376f98fe012b .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubPerimeterHSM.o.d 
	@${RM} ${OBJECTDIR}/SubPerimeterHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubPerimeterHSM.o.d" -o ${OBJECTDIR}/SubPerimeterHSM.o SubPerimeterHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/SubTowerHSM.o: SubTowerHSM.c  .generated_files/flags/default/2b15b954043a0b3b2439c300b3b020033ebbcfac .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/SubTowerHSM.o.d 
	@${RM} ${OBJECTDIR}/SubTowerHSM.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/SubTowerHSM.o.d" -o ${OBJECTDIR}/SubTowerHSM.o SubTowerHSM.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/ES_Framework.o: ../../ECE118/src/ES_Framework.c  .generated_files/flags/default/53d5f52b7aebf92a2446b7716148e987bb0c6c6a .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Framework.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Framework.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_Framework.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_Framework.o ../../ECE118/src/ES_Framework.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o: ../../ECE118/src/ES_CheckEvents.c  .generated_files/flags/default/dbd3598de0fe34de6278d5eb8332461612e5b919 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_CheckEvents.o ../../ECE118/src/ES_CheckEvents.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/ES_Timers.o: ../../ECE118/src/ES_Timers.c  .generated_files/flags/default/3a1d13428d937de31d40e68870eccbf7bbb0c8c8 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Timers.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Timers.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_Timers.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_Timers.o ../../ECE118/src/ES_Timers.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/ES_Queue.o: ../../ECE118/src/ES_Queue.c  .generated_files/flags/default/6cb03a29c8a77c690c32a4e45da9d62eb660986f .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Queue.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_Queue.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_Queue.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_Queue.o ../../ECE118/src/ES_Queue.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/ES_PostList.o: ../../ECE118/src/ES_PostList.c  .generated_files/flags/default/4040a46ab2375885a5aba136e2ce4b72cbdae897 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_PostList.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_PostList.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_PostList.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_PostList.o ../../ECE118/src/ES_PostList.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o: ../../ECE118/src/ES_KeyboardInput.c  .generated_files/flags/default/d356427e25f403eaf80b93d2b7bfc29be17c7636 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_KeyboardInput.o ../../ECE118/src/ES_KeyboardInput.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/ES_TattleTale.o: ../../ECE118/src/ES_TattleTale.c  .generated_files/flags/default/12559f76a06f860b1186bb847bb49d4a45c70c27 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/ES_TattleTale.o.d" -o ${OBJECTDIR}/_ext/720413242/ES_TattleTale.o ../../ECE118/src/ES_TattleTale.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/BOARD.o: ../../ECE118/src/BOARD.c  .generated_files/flags/default/823252fbf9f16dfb22e16b0160ec1428e9a987e7 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/BOARD.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/BOARD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/BOARD.o.d" -o ${OBJECTDIR}/_ext/720413242/BOARD.o ../../ECE118/src/BOARD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/serial.o: ../../ECE118/src/serial.c  .generated_files/flags/default/df9c0ade4dc7c7c5bf1151f12ccb7602d3caae74 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/serial.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/serial.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/serial.o.d" -o ${OBJECTDIR}/_ext/720413242/serial.o ../../ECE118/src/serial.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/AD.o: ../../ECE118/src/AD.c  .generated_files/flags/default/966cae85fbe8d3bfe66f932262825f5e5064b82d .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/AD.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/AD.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/AD.o.d" -o ${OBJECTDIR}/_ext/720413242/AD.o ../../ECE118/src/AD.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/IO_Ports.o: ../../ECE118/src/IO_Ports.c  .generated_files/flags/default/e8095116bd06b24ed5fd0f49fd0954312313087f .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/IO_Ports.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/IO_Ports.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/IO_Ports.o.d" -o ${OBJECTDIR}/_ext/720413242/IO_Ports.o ../../ECE118/src/IO_Ports.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/pwm.o: ../../ECE118/src/pwm.c  .generated_files/flags/default/40564243616d2465f66d2728247461ba13a79758 .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/pwm.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/pwm.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/pwm.o.d" -o ${OBJECTDIR}/_ext/720413242/pwm.o ../../ECE118/src/pwm.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/RC_Servo.o: ../../ECE118/src/RC_Servo.c  .generated_files/flags/default/61454380369e14ede5d123092ed7d8a0071a58bc .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/RC_Servo.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/RC_Servo.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/RC_Servo.o.d" -o ${OBJECTDIR}/_ext/720413242/RC_Servo.o ../../ECE118/src/RC_Servo.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
${OBJECTDIR}/_ext/720413242/LED.o: ../../ECE118/src/LED.c  .generated_files/flags/default/481ba49c6af34e6f6b8c5215a55b9941cf06202a .generated_files/flags/default/da39a3ee5e6b4b0d3255bfef95601890afd80709
	@${MKDIR} "${OBJECTDIR}/_ext/720413242" 
	@${RM} ${OBJECTDIR}/_ext/720413242/LED.o.d 
	@${RM} ${OBJECTDIR}/_ext/720413242/LED.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -fno-common -I"." -I"../../ECE118/include" -MP -MMD -MF "${OBJECTDIR}/_ext/720413242/LED.o.d" -o ${OBJECTDIR}/_ext/720413242/LED.o ../../ECE118/src/LED.c    -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)    
	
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
	${MP_CC} $(MP_EXTRA_LD_PRE) -g -mdebugger -D__MPLAB_DEBUGGER_SIMULATOR=1 -mprocessor=$(MP_PROCESSOR_OPTION)  -o ${DISTDIR}/SluggyPotter.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX} ${OBJECTFILES_QUOTED_IF_SPACED}          -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)      -Wl,--defsym=__MPLAB_BUILD=1$(MP_EXTRA_LD_POST)$(MP_LINKER_FILE_OPTION),--defsym=__MPLAB_DEBUG=1,--defsym=__DEBUG=1,-D=__DEBUG_D,--defsym=__MPLAB_DEBUGGER_SIMULATOR=1,--defsym=_min_heap_size=10,--no-code-in-dinit,--no-dinit-in-serial-mem,-Map="${DISTDIR}/${PROJECTNAME}.${IMAGE_TYPE}.map",--memorysummary,${DISTDIR}/memoryfile.xml 
	
else
${DISTDIR}/SluggyPotter.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk   ../../ECE118/bootloader320.ld
	@${MKDIR} ${DISTDIR} 
	${MP_CC} $(MP_EXTRA_LD_PRE)  -mprocessor=$(MP_PROCESSOR_OPTION)  -o ${DISTDIR}/SluggyPotter.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX} ${OBJECTFILES_QUOTED_IF_SPACED}          -DXPRJ_default=$(CND_CONF)    $(COMPARISON_BUILD)  -Wl,--defsym=__MPLAB_BUILD=1$(MP_EXTRA_LD_POST)$(MP_LINKER_FILE_OPTION),--defsym=_min_heap_size=10,--no-code-in-dinit,--no-dinit-in-serial-mem,-Map="${DISTDIR}/${PROJECTNAME}.${IMAGE_TYPE}.map",--memorysummary,${DISTDIR}/memoryfile.xml 
	${MP_CC_DIR}/xc32-bin2hex ${DISTDIR}/SluggyPotter.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX} 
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
