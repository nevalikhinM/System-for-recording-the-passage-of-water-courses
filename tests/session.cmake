# Run two sessions in an isolated test directory.
set(dir "${CMAKE_CURRENT_BINARY_DIR}/session")
file(MAKE_DIRECTORY "${dir}")
file(WRITE "${dir}/students.txt" "DRIVING_SCHOOL 1\n")
function(run_session input)
    file(WRITE "${dir}/input.txt" "${input}")
    execute_process(COMMAND "${PROGRAM}" WORKING_DIRECTORY "${dir}"
        INPUT_FILE "${dir}/input.txt" OUTPUT_VARIABLE output ERROR_VARIABLE err
        ENCODING UTF-8 RESULT_VARIABLE result TIMEOUT 10)
    if(NOT result EQUAL 0)
        message(FATAL_ERROR "${err}")
    endif()
    foreach(expected IN LISTS ARGN)
        string(FIND "${output}" "${expected}" pos)
        if(pos EQUAL -1)
            message(FATAL_ERROR "Missing expected output: ${expected}")
        endif()
    endforeach()
endfunction()

run_session("x\n1\nEmma Carter\n5\n1\n4\n1\n2\n4\n1\n1\n5\n1\n1\n6\n1\n2\n7\n1\n6\n1\n1\n7\n1\n0\n0\n"
    "Enter a whole number" "Action unavailable. Current stage: Theory"
    "Action unavailable. Current stage: Internal exam" "Exam passed, awaiting admission")
run_session("7\n1\n1\n3\n1\n0\n"
    "Emma Carter  |  Admitted to the service center exam"
    "1. Theory - Failed" "5. Internal exam - Passed")
file(READ "${dir}/students.txt" saved)
if(NOT saved STREQUAL "DRIVING_SCHOOL 1\n\"Emma Carter\" T- T+ D+ E- E+ A\n")
    message(FATAL_ERROR "Unexpected saved data: ${saved}")
endif()
