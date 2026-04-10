include("${CMAKE_CURRENT_LIST_DIR}/rule.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/file.cmake")

set(CAN_TX_V02_default_library_list )

# Handle files with suffix (s|as|asm|AS|ASM|As|aS|Asm), for group default-XC8
if(CAN_TX_V02_default_default_XC8_FILE_TYPE_assemble)
add_library(CAN_TX_V02_default_default_XC8_assemble OBJECT ${CAN_TX_V02_default_default_XC8_FILE_TYPE_assemble})
    CAN_TX_V02_default_default_XC8_assemble_rule(CAN_TX_V02_default_default_XC8_assemble)
    list(APPEND CAN_TX_V02_default_library_list "$<TARGET_OBJECTS:CAN_TX_V02_default_default_XC8_assemble>")

endif()

# Handle files with suffix S, for group default-XC8
if(CAN_TX_V02_default_default_XC8_FILE_TYPE_assemblePreprocess)
add_library(CAN_TX_V02_default_default_XC8_assemblePreprocess OBJECT ${CAN_TX_V02_default_default_XC8_FILE_TYPE_assemblePreprocess})
    CAN_TX_V02_default_default_XC8_assemblePreprocess_rule(CAN_TX_V02_default_default_XC8_assemblePreprocess)
    list(APPEND CAN_TX_V02_default_library_list "$<TARGET_OBJECTS:CAN_TX_V02_default_default_XC8_assemblePreprocess>")

endif()

# Handle files with suffix [cC], for group default-XC8
if(CAN_TX_V02_default_default_XC8_FILE_TYPE_compile)
add_library(CAN_TX_V02_default_default_XC8_compile OBJECT ${CAN_TX_V02_default_default_XC8_FILE_TYPE_compile})
    CAN_TX_V02_default_default_XC8_compile_rule(CAN_TX_V02_default_default_XC8_compile)
    list(APPEND CAN_TX_V02_default_library_list "$<TARGET_OBJECTS:CAN_TX_V02_default_default_XC8_compile>")

endif()


# Main target for this project
add_executable(CAN_TX_V02_default_image_uBPInpy3 ${CAN_TX_V02_default_library_list})

set_target_properties(CAN_TX_V02_default_image_uBPInpy3 PROPERTIES
    OUTPUT_NAME "default"
    SUFFIX ".elf"
    ADDITIONAL_CLEAN_FILES "${output_extensions}"
    RUNTIME_OUTPUT_DIRECTORY "${CAN_TX_V02_default_output_dir}")
target_link_libraries(CAN_TX_V02_default_image_uBPInpy3 PRIVATE ${CAN_TX_V02_default_default_XC8_FILE_TYPE_link})

# Add the link options from the rule file.
CAN_TX_V02_default_link_rule( CAN_TX_V02_default_image_uBPInpy3)


