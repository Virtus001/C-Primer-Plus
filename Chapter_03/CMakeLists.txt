
# add_executable(program_03.01)
# target_sources(
#     program_03.01
#     PRIVATE
#     program_03.01/program_03.01.cpp
# )
# set_target_properties(
#     program_03.01
#     PROPERTIES
#     RUNTIME_OUTPUT_DIRECTORY "${EXECUTABLE_OUTPUT_DIRECTORY}/Chapter_03"
# )

# add_executable(program_03.02)
# target_sources(
#     program_03.02
#     PRIVATE
#     program_03.02/program_03.02.cpp
# )
# set_target_properties(
#     program_03.02
#     PROPERTIES
#     RUNTIME_OUTPUT_DIRECTORY "${EXECUTABLE_OUTPUT_DIRECTORY}/Chapter_03"
# )

file(
    GLOB program_dirs
    LIST_DIRECTORIES true
    "${CMAKE_CURRENT_SOURCE_DIR}/*"
)

foreach(program_dir ${program_dirs})
    if(IS_DIRECTORY ${program_dir})
        get_filename_component(exec_name ${program_dir} NAME)
        file(GLOB cpp_files "${program_dir}/*.cpp")
        add_executable(${exec_name} ${cpp_files})
        get_filename_component(chapter_name ${CMAKE_CURRENT_SOURCE_DIR} NAME)
        set_target_properties(
            ${exec_name}
            PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${EXECUTABLE_OUTPUT_DIRECTORY}/${chapter_name}"
        )
    endif()
endforeach()

