# Build Tools Template
# Copyright (C) 2024-2027 by Thomas Dreibholz
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <http://www.gnu.org/licenses/>.
#
# Contact: thomas.dreibholz@gmail.com


#############################################################################
#### VERSION FILE                                                        ####
#############################################################################

CONFIGURE_FILE(
   "${CMAKE_CURRENT_SOURCE_DIR}/package-version.h.in"
   "${CMAKE_CURRENT_BINARY_DIR}/package-version.h"
   @ONLY
)
INCLUDE_DIRECTORIES(${CMAKE_CURRENT_BINARY_DIR})


#############################################################################
#### LIBRARIES                                                           ####
#############################################################################

# ====== libexamplelibrary ==================================================
IF (WITH_LIBEXAMPLELIBRARY)
   SET(libexamplelibrary_headers example-library.h)
   SET(libexamplelibrary_sources example-library.cc)

   INSTALL(FILES       ${libexamplelibrary_headers}
           DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/example)

   # --- Library targets ----------------------------------------------------
   IF (WITH_STATIC_LIBRARIES)
      ADD_LIBRARY(libexamplelibrary-static STATIC ${libexamplelibrary_sources})
   ENDIF()
   IF (WITH_SHARED_LIBRARIES)
      ADD_LIBRARY(libexamplelibrary-shared SHARED ${libexamplelibrary_sources})
   ENDIF()

   FOREACH(TYPE shared;static)
      IF ( (("${TYPE}" STREQUAL "static") AND (WITH_STATIC_LIBRARIES)) OR
           (("${TYPE}" STREQUAL "shared") AND (WITH_SHARED_LIBRARIES)) )
         SET_TARGET_PROPERTIES(libexamplelibrary-${TYPE} PROPERTIES
            OUTPUT_NAME                examplelibrary
            CLEAN_DIRECT_OUTPUT        1
            VERSION                    ${PROJECT_VERSION}
            SOVERSION                  ${PROJECT_VERSION_MAJOR}
            WINDOWS_EXPORT_ALL_SYMBOLS ON
         )
         IF (MSVC)
            SET_TARGET_PROPERTIES(libexamplelibrary-${TYPE} PROPERTIES
               COMPILE_PDB_NAME "examplelibrary-${TYPE}"
            )
            IF ("${TYPE}" STREQUAL "static")
               SET_TARGET_PROPERTIES(libexamplelibrary-${TYPE} PROPERTIES
                  ARCHIVE_OUTPUT_NAME "examplelibrary-static"
               )
            ENDIF()
         ENDIF()

         TARGET_INCLUDE_DIRECTORIES(libexamplelibrary-${TYPE} PUBLIC
                                    ${CMAKE_CURRENT_SOURCE_DIR})
         IF (NOT MSVC)
            TARGET_COMPILE_OPTIONS(libexamplelibrary-${TYPE} PRIVATE
                                   -Wall -Wextra -Wpedantic -Wsign-conversion)
         ELSE()
            TARGET_COMPILE_OPTIONS(libexamplelibrary-${TYPE} PRIVATE /W4)
         ENDIF()
         # TARGET_LINK_LIBRARIES(libexamplelibrary-${TYPE} ...)

         INSTALL(TARGETS             libexamplelibrary-${TYPE}
                 RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
                 ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
                 LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
      ENDIF()
   ENDFOREACH()

   # --- Generate pkg-config metadata ---------------------------------------
   CONFIGURE_FILE(
      ${CMAKE_CURRENT_SOURCE_DIR}/libexamplelibrary.pc.in
      ${CMAKE_CURRENT_BINARY_DIR}/libexamplelibrary.pc
      @ONLY
   )
   SET_PROPERTY(DIRECTORY APPEND PROPERTY ADDITIONAL_CLEAN_FILES
                ${CMAKE_CURRENT_BINARY_DIR}/libexamplelibrary.pc)
   INSTALL(FILES       ${CMAKE_CURRENT_BINARY_DIR}/libexamplelibrary.pc
           DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
ENDIF()


#############################################################################
#### PROGRAMS                                                            ####
#############################################################################

IF (STATIC_BUILD OR (NOT WITH_SHARED_LIBRARIES))
   SET(libraryType static)
ELSE()
   SET(libraryType shared)
ENDIF()

# ====== Example Program 1 ==================================================
IF (WITH_EXAMPLE_PROGRAM1)
   ADD_EXECUTABLE(example-program1 example-program1.c)
   IF (NOT MSVC)
      TARGET_COMPILE_OPTIONS(example-program1 PRIVATE -Wall -Wextra -Wpedantic)
   ELSE()
      TARGET_COMPILE_OPTIONS(example-program1 PRIVATE /W4)
   ENDIF()
   IF (WIN32)
      TARGET_INCLUDE_DIRECTORIES(example-program1 PRIVATE ${GETOPT_INCLUDE_DIR})
      TARGET_LINK_LIBRARIES(example-program1 ${GETOPT_LIBRARY})
   ENDIF()
   IF (WITH_I18N)
      IF (Intl_INCLUDE_DIRS)
         TARGET_INCLUDE_DIRECTORIES(example-program1 PRIVATE ${Intl_INCLUDE_DIRS})
      ENDIF()
      IF (Intl_LIBRARIES)
         TARGET_LINK_LIBRARIES(example-program1 ${Intl_LIBRARIES})
      ENDIF()
   ENDIF()
   INSTALL(TARGETS     example-program1   RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
   INSTALL(FILES       example-program1.1 DESTINATION         ${CMAKE_INSTALL_MANDIR}/man1)
   INSTALL(FILES       example-program1.bash-completion
           DESTINATION ${CMAKE_INSTALL_DATADIR}/bash-completion/completions
           RENAME      example-program1)
ENDIF()

# ====== Example Program 2 ==================================================
IF (WITH_EXAMPLE_PROGRAM2)
   ADD_EXECUTABLE(example-program2 example-program2.cc)
   TARGET_LINK_LIBRARIES(example-program2 libexamplelibrary-${libraryType})
   IF (NOT MSVC)
      TARGET_COMPILE_OPTIONS(example-program2 PRIVATE -Wall -Wextra -Wpedantic)
   ELSE()
      TARGET_COMPILE_OPTIONS(example-program2 PRIVATE /W4)
   ENDIF()
   IF (WIN32)
      TARGET_INCLUDE_DIRECTORIES(example-program2 PRIVATE ${GETOPT_INCLUDE_DIR})
      TARGET_LINK_LIBRARIES(example-program2 ${GETOPT_LIBRARY})
   ENDIF()
   IF (WITH_I18N)
      IF (Intl_INCLUDE_DIRS)
         TARGET_INCLUDE_DIRECTORIES(example-program2 PRIVATE ${Intl_INCLUDE_DIRS})
      ENDIF()
      IF (Intl_LIBRARIES)
         TARGET_LINK_LIBRARIES(example-program2 ${Intl_LIBRARIES})
      ENDIF()
   ENDIF()
   INSTALL(TARGETS     example-program2   RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
   INSTALL(FILES       example-program2.1 DESTINATION         ${CMAKE_INSTALL_MANDIR}/man1)
   INSTALL(FILES       example-program2.bash-completion
           DESTINATION ${CMAKE_INSTALL_DATADIR}/bash-completion/completions
           RENAME      example-program2)
ENDIF()

# ====== Example Script 1 ===================================================
IF (WITH_EXAMPLE_SCRIPT1)
   CONFIGURE_FILE(example-script1 example-script1.versioned @ONLY)
   SET_PROPERTY(DIRECTORY APPEND PROPERTY ADDITIONAL_CLEAN_FILES
                ${CMAKE_CURRENT_BINARY_DIR}/example-script1.versioned)
   INSTALL(PROGRAMS    ${CMAKE_CURRENT_BINARY_DIR}/example-script1.versioned
           DESTINATION ${CMAKE_INSTALL_BINDIR}
           RENAME      example-script1)
   INSTALL(FILES       example-script1.1 DESTINATION ${CMAKE_INSTALL_MANDIR}/man1)
   INSTALL(FILES       example-script1.bash-completion
           DESTINATION ${CMAKE_INSTALL_DATADIR}/bash-completion/completions
           RENAME      example-script1)
ENDIF()

# ====== Example Script 2 ===================================================
IF (WITH_EXAMPLE_SCRIPT2)
   CONFIGURE_FILE(example-script2 example-script2.versioned @ONLY)
   SET_PROPERTY(DIRECTORY APPEND PROPERTY ADDITIONAL_CLEAN_FILES
                ${CMAKE_CURRENT_BINARY_DIR}/example-script2.versioned)
   INSTALL(PROGRAMS    ${CMAKE_CURRENT_BINARY_DIR}/example-script2.versioned
           DESTINATION ${CMAKE_INSTALL_BINDIR}
           RENAME      example-script2)
   INSTALL(FILES       example-script2.1 DESTINATION ${CMAKE_INSTALL_MANDIR}/man1)
   INSTALL(FILES       example-script2.bash-completion
           DESTINATION ${CMAKE_INSTALL_DATADIR}/bash-completion/completions
           RENAME      example-script2)
ENDIF()


#############################################################################
#### EXAMPLES                                                            ####
#############################################################################

IF (WITH_EXAMPLES)
   INSTALL(FILES
              example-file1.txt
              example-file2.jpeg
           DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/build-tools-template/examples)
ENDIF()
