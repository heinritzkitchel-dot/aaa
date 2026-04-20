# BUILD_TYPE = PROD  : production release
# BUILD_TYPE = DEBUG : temporary debug build
# BUILD_TYPE = DEVEL : development release
# Implements: PLF014
BUILD_TYPE			= 'DEBUG'
PROJ_NAME			= 'PJ_SAIC_PBL'

# Compiler Type Choice 
			# COMPILER_CHOICE = TASKING     : Tasking V4 Compiler
			# COMPILER_CHOICE = GNU         : GNU Hightec Compiler
			# COMPILER_CHOICE = WINDRIVER   : WINDRIVER Compiler
            # COMPILER_CHOICE = ARM         : ARM Compiler
COMPILER_CHOICE = 'GNU'

# General configuration:
OUTPUT_DIR          = 'output'
LOG_DIR             = 'log'
COMPILER_TOOL       = 'Hightec'
COMPILER_ROOT       = 'D:/HIGHTEC/toolchains/tricore/v4.9.4.1/bin' #fill you compiler location


# CPU target--------------------------------------------------------------------------------------------------------
if COMPILER_CHOICE   == 'TASKING':
	CPU_TARGET          = ''
	CPU_USED            = ''

elif COMPILER_CHOICE == 'GNU':
	CPU_TARGET          = 'tc38xx'
	CPU_ARCHI           = 'tc38x'

elif COMPILER_CHOICE == 'WINDRIVER':
	CPU_TARGET          = 'TC162PMG:cross'
	CPU_USED            = ''

elif COMPILER_CHOICE == 'ARM':
	CPU_TARGET          = ''
	CPU_ARCHI           = ''

# Compiler configuration:-------------------------------------------------------------------------------------------
if COMPILER_CHOICE   == 'TASKING':
	COMPILER_DEFINES        = [''] 
	COMPILER_FLAGS		    = ''

elif COMPILER_CHOICE == 'GNU':
	COMPILER_DEFINES        = ['-D__HIGHTEC__'] 
	COMPILER_FLAGS			= ' -DCANIF_VARIANT_INFO=0 \
								-DSECURITY_STARTUP_ENABLE \
                                -DDEMO_APP=0 \
                                -DTEST_APP=1 \
                                -DAPP_SW=2 \
                                -DNOT_READY_FOR_TESTING_OR_DEPLOYMENT \
								-D_HIGHTEC_C_IFXHSMHIGH_ \
                                -g \
								-O2 \
								-fshort-double \
								-gdwarf-2 \
								-Wall -std=c99 \
								-W \
								-mtc162 \
								-Wno-unused-variable \
								-Wno-empty-body \
								-Wbad-function-cast \
								-Wstrict-prototypes \
								-Wmissing-noreturn \
								-Wnested-externs \
								-fno-builtin \
								-Wno-unused-parameter \
								-Wno-pointer-to-int-cast \
								-Wfloat-equal \
								-nostartfiles \
								-fno-common \
								-ffreestanding \
								-meabi \
								-fno-short-enums \
								-fpeel-loops \
								-falign-functions=4 \
								-funsigned-bitfields \
								-fno-asm \
								-fno-ivopts \
								-fno-peephole2 \
								-mcpu=tc38xx \
								-ffunction-sections \
								-fdata-sections \
								-fstrict-volatile-bitfields'

elif COMPILER_CHOICE == 'WINDRIVER':
    COMPILER_DEFINES    =   ['DISABLE_MCAL_INTERMODULE_ASR_CHECK',\
                            'DIAB',\
                            '__DCC__',\
                            'TC38x',\
                            'CANIF_VARIANT_INFO=0',\
                            'DEMO_APP=0',\
                            'TEST_APP=1',\
                            'APP_SW=2',\
                            'NOT_READY_FOR_TESTING_OR_DEPLOYMENT']

    COMPILER_FLAGS 		=   [
                            '-Xdialect-c99',\
                            '-Xkeywords=0x14',\
                            '-XO',\
                            '-g3',\
                            '-Xsize-opt',\
                            '-Xsmall-data=0',\
                            '-Xsmall-const=0',\
                            '-Xno-common',\
                            '-Xdebug-dwarf2',\
                            '-Xdebug-local-all',\
                            '-Xdebug-local-cie',\
                            '-Xdebug-struct-all',\
                            '-Xdebug-inline-on',\
                            '-Xforce-declarations',\
                            '-ee1481',\
                            '-Xlink-time-lint',\
                            '-Xmacro-undefined-warn',\
                            '-O',\
                            '-Xinline=10',\
                            '-Xinline-without-body-warn',\
                            '-c']

elif COMPILER_CHOICE == 'ARM':
	COMPILER_DEFINES        = [''] 
	COMPILER_FLAGS			= ''


# Assembler configuration:-------------------------------------------------------------------------------------------
if COMPILER_CHOICE   == 'TASKING':
	ASSEMBLER_DEFINES       = COMPILER_DEFINES
	ASSEMBLER_FLAGS         = ''

elif COMPILER_CHOICE == 'GNU':
	ASSEMBLER_DEFINES       = COMPILER_DEFINES
	ASSEMBLER_FLAGS			= COMPILER_FLAGS

elif COMPILER_CHOICE == 'WINDRIVER':
    ASSEMBLER_DEFINES   =  ['-g',\
                            '-Xisa-vle',\
                            '-Xasm-debug-on',\
                            '-Xdebug-dwarf2',\
                            '-Xsemi-is-newline']
    ASSEMBLER_FLAGS     = COMPILER_FLAGS

elif COMPILER_CHOICE == 'ARM':
	ASSEMBLER_DEFINES       = COMPILER_DEFINES
	ASSEMBLER_FLAGS			= COMPILER_FLAGS

    
# Libraries to include:----------------------------------------------------------------------------------------------
if COMPILER_CHOICE   == 'TASKING':
	ADD_LIBRARIES        = []
elif COMPILER_CHOICE == 'GNU':
	ADD_LIBRARIES        = []
elif COMPILER_CHOICE == 'WINDRIVER':
	ADD_LIBRARIES        = []
elif COMPILER_CHOICE == 'ARM':
	ADD_LIBRARIES        = []


LIBRARY_PATHS       =   []
OBJECT_FILE         =   []

# Linker configuration:----------------------------------------------------------------------------------------------

#No optimization		 	-OCLTXY --optimize=0 -O0
#Default optimization 		-OcLtxy --optimize=1 -O1
#All optimizations 	 		-Ocltxy --optimize=2 -O2

if COMPILER_CHOICE   == 'TASKING':
	LINKER_FLAGS      = ''
	LINKER_FILE       = ''
elif COMPILER_CHOICE == 'GNU':  
	LINKER_FLAGS      = '-O2 \
						-nodefaultlibs \
						-nostdlib \
						-nostartfiles \
						-Wl,--allow-multiple-definition \
						-Wl,--cref \
						-Wl,--oformat=elf32-tricore \
						-Wl,--mcpu=tc162 \
						-Wl,--gc-sections \
						-Wl,-n \
						-Wl,--relax \
						-Wl,--warn-once \
						-Wl,--extmap="a"'

						
	LINKER_FILE       = r'Ecu\Platform\link\SAIC_HIGHTEC_PBL.ld'
	
elif COMPILER_CHOICE == 'WINDRIVER':
	LINKER_FLAGS      = ['-tTC162PMG:cross']
	LINKER_FILE       = r'Ecu\Platform\tc38x\toolchain\link\HWIOBOOT.lpp'
elif COMPILER_CHOICE == 'ARM':
	LINKER_FLAGS      = ''
	LINKER_FILE       = ''

#centralized header directory::----------------------------------------------------------------------------------------------
if COMPILER_CHOICE   == 'TASKING':
	CEN_HEADER_DIR   = 'output\inc'

elif COMPILER_CHOICE == 'GNU':
	CEN_HEADER_DIR   = 'output\inc'

elif COMPILER_CHOICE == 'WINDRIVER':
	CEN_HEADER_DIR   = 'output\inc'

elif COMPILER_CHOICE == 'ARM':
	CEN_HEADER_DIR   = 'output\inc'