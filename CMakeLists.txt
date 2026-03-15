cmake_minimum_required(VERSION 3.10)
project(IUPExample C)

set(IUP_DIR ${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/iup)
set(CD_DIR ${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/cd)
set(SQLITE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/sqlite-amalgamation-3510300)

add_executable(IUPExample WIN32
    main.c
    resources.rc
    mainwindow.h
    mainwindow.c
    ${SQLITE_DIR}/sqlite3.c
    employee.h employee.c
)

target_include_directories(IUPExample PRIVATE
    "${IUP_DIR}/include"
    "${CD_DIR}/include"
    "${SQLITE_DIR}"
)

target_link_directories(IUPExample PRIVATE
    "${IUP_DIR}"
    "${CD_DIR}"
)

target_link_libraries(IUPExample PRIVATE
    iup
    iupcontrols
    gdi32
    comdlg32
    comctl32
    uuid
    ole32
    advapi32
    shell32
    user32
)
