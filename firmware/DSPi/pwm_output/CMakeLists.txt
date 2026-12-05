set_property(DIRECTORY PROPERTY COMPILE_OPTIONS "")

add_library(f_pwm_dynamic_modules STATIC
        f_pwm_filters.c
)

add_library(i_pwm_dynamic_modules STATIC
        i_pwm_filters.c
)


target_link_directories(DSPi PRIVATE ${CMAKE_CURRENT_LIST_DIR})

target_compile_options(f_pwm_dynamic_modules PRIVATE  -g -DPICO_NO_FLASH=0   -O3 -mcpu=cortex-m33 -mfloat-abi=softfp -mfpu=fpv5-sp-d16 -fno-fp-int-builtin-inexact -ffast-math  -funsafe-math-optimizations)

target_compile_options(i_pwm_dynamic_modules PRIVATE  -g -DPICO_NO_FLASH=0  -O3 -mcpu=cortex-m0plus)


function(pico_add_dis_output_src TARGET)
        add_custom_command(
                TARGET ${TARGET} POST_BUILD
                COMMAND ${CMAKE_OBJDUMP} -S $<TARGET_FILE:${TARGET}> > ${CMAKE_CURRENT_BINARY_DIR}/$<TARGET_PROPERTY:${TARGET},NAME>.lst
                COMMENT "Generating disassembly with source listing: $<TARGET_PROPERTY:${TARGET},NAME>.lst"
        )
endfunction()

pico_add_dis_output_src(f_pwm_dynamic_modules) 
pico_add_dis_output_src(i_pwm_dynamic_modules)

