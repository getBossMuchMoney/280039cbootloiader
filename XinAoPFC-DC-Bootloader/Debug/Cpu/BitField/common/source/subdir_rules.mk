################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
Cpu/BitField/common/source/%.obj: ../Cpu/BitField/common/source/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: C2000 Compiler'
	"D:/ti/ccs1210/ccs/tools/compiler/ti-cgt-c2000_22.6.0.LTS/bin/cl2000" -v28 -ml -mt --cla_support=cla2 --float_support=fpu32 --tmu_support=tmu0 --vcu_support=vcrc -Ooff --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Cpu/DriverLib" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Cpu/DriverLib/inc" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Cpu/BitField/headers/include" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Cpu/BitField/common/include" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader" --include_path="D:/ti/ccs1210/ccs/tools/compiler/ti-cgt-c2000_22.6.0.LTS/include" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Driver" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Driver/Flash" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/App" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Module" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Module/flashmodule" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Kernel" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Cpu/BitField/Common/include" --advice:performance=all --define=_FLASH --define=CPU1 -g --diag_warning=225 --diag_wrap=off --display_error_number --gen_func_subsections=on --abi=coffabi --preproc_with_compile --preproc_dependency="Cpu/BitField/common/source/$(basename $(<F)).d_raw" --obj_directory="Cpu/BitField/common/source" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

Cpu/BitField/common/source/%.obj: ../Cpu/BitField/common/source/%.asm $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: C2000 Compiler'
	"D:/ti/ccs1210/ccs/tools/compiler/ti-cgt-c2000_22.6.0.LTS/bin/cl2000" -v28 -ml -mt --cla_support=cla2 --float_support=fpu32 --tmu_support=tmu0 --vcu_support=vcrc -Ooff --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Cpu/DriverLib" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Cpu/DriverLib/inc" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Cpu/BitField/headers/include" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Cpu/BitField/common/include" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader" --include_path="D:/ti/ccs1210/ccs/tools/compiler/ti-cgt-c2000_22.6.0.LTS/include" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Driver" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Driver/Flash" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/App" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Module" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Module/flashmodule" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Kernel" --include_path="D:/projects/280039C/XinAoPFC-DC-Bootloader/Cpu/BitField/Common/include" --advice:performance=all --define=_FLASH --define=CPU1 -g --diag_warning=225 --diag_wrap=off --display_error_number --gen_func_subsections=on --abi=coffabi --preproc_with_compile --preproc_dependency="Cpu/BitField/common/source/$(basename $(<F)).d_raw" --obj_directory="Cpu/BitField/common/source" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


