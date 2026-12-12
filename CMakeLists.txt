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

CMAKE_MINIMUM_REQUIRED(VERSION 3.12)
SET(BUILD_MAJOR "0")
SET(BUILD_MINOR "1")
SET(BUILD_PATCH "5~alpha1")
SET(BUILD_VERSION ${BUILD_MAJOR}.${BUILD_MINOR}.${BUILD_PATCH})
STRING(REGEX MATCH "^[0-9]+(\\.[0-9]+)?(\\.[0-9]+)?(\\.[0-9]+)?" CMAKE_COMPAT_VERSION "${BUILD_MAJOR}.${BUILD_MINOR}.${BUILD_PATCH}")
PROJECT(td-build-tools-template
        VERSION      "${CMAKE_COMPAT_VERSION}"
        LANGUAGES    C CXX
        HOMEPAGE_URL "https://www.nntb.no/~dreibh/build-tools-template")
SET(PROJECT_SOURCE_URL     "https://github.com/dreibh/build-tools-template")
SET(PROJECT_BUGTRACKER_URL "https://github.com/dreibh/build-tools-template/issues")
SET(PROJECT_COPYRIGHT      "Copyright (C) 2024-2027 by Thomas Dreibholz")

SET(CMAKE_C_STANDARD            23)
SET(CMAKE_C_STANDARD_REQUIRED   ON)
SET(CMAKE_C_EXTENSIONS          OFF)

SET(CMAKE_CXX_STANDARD          20)
SET(CMAKE_CXX_STANDARD_REQUIRED ON)
SET(CMAKE_CXX_EXTENSIONS        OFF)


#############################################################################
#### CMAKE INCLUDES                                                      ####
#############################################################################

INCLUDE(CheckCCompilerFlag)
INCLUDE(CheckCSourceCompiles)
INCLUDE(CheckCSourceRuns)
INCLUDE(CheckIncludeFile)
INCLUDE(CheckStructHasMember)
INCLUDE(CheckSymbolExists)
INCLUDE(CheckTypeSize)
INCLUDE(FindPackageHandleStandardArgs)
INCLUDE(GNUInstallDirs)


#############################################################################
#### TESTING                                                             ####
#############################################################################

INCLUDE(CTest)


#############################################################################
#### PACKAGING                                                           ####
#############################################################################

SET(CPACK_SOURCE_GENERATOR "TXZ")
SET(CPACK_SOURCE_PACKAGE_FILE_NAME
    "${CMAKE_PROJECT_NAME}-${BUILD_MAJOR}.${BUILD_MINOR}.${BUILD_PATCH}")
SET(CPACK_SOURCE_IGNORE_FILES "\\\\.git;\\\\.swp$;~$;\\\\.\\\\#;/\\\\#")
LIST(APPEND CPACK_SOURCE_IGNORE_FILES "^${PROJECT_SOURCE_DIR}/${CMAKE_PROJECT_NAME}[_-]")
LIST(APPEND CPACK_SOURCE_IGNORE_FILES "\\\\.make$|\\\\.log$|\\\\.pc$|\\\\.versioned$")
LIST(APPEND CPACK_SOURCE_IGNORE_FILES "/CMakeCache\\\\.txt$")
LIST(APPEND CPACK_SOURCE_IGNORE_FILES "/(CMakeFiles|CMakeScripts|_CPack_Packages)/")
LIST(APPEND CPACK_SOURCE_IGNORE_FILES "/LC_MESSAGES/|\\\\.pot$|\\\\.merged\\\\.po$|\\\\.g?mo$")
LIST(APPEND CPACK_SOURCE_IGNORE_FILES "/package-version\\\\.h$")
LIST(APPEND CPACK_SOURCE_IGNORE_FILES "/packaging\\\\.conf$")
LIST(APPEND CPACK_SOURCE_IGNORE_FILES "^${PROJECT_SOURCE_DIR}/(po.*/|src.*/|)Makefile$")
LIST(APPEND CPACK_SOURCE_IGNORE_FILES "/(cmake_install|CTestTestfile)\\\\.cmake$")
LIST(APPEND CPACK_SOURCE_IGNORE_FILES "^${PROJECT_SOURCE_DIR}/[^/]*\\\\.cmake$")
LIST(APPEND CPACK_SOURCE_IGNORE_FILES "^${PROJECT_SOURCE_DIR}/DartConfiguration\\\\.tcl$")
LIST(APPEND CPACK_SOURCE_IGNORE_FILES "^${PROJECT_SOURCE_DIR}/Testing/")

INCLUDE(CPack)

ADD_CUSTOM_TARGET(dist COMMAND ${CMAKE_MAKE_PROGRAM} clean package_source)


#############################################################################
#### UNINSTALL                                                           ####
#############################################################################

IF (NOT TARGET uninstall)
   CONFIGURE_FILE(
      "${CMAKE_CURRENT_SOURCE_DIR}/cmake/cmake-uninstall.cmake.in"
      "${CMAKE_CURRENT_BINARY_DIR}/cmake-uninstall.cmake"
      @ONLY)

   ADD_CUSTOM_TARGET(uninstall
      COMMAND ${CMAKE_COMMAND} -P ${CMAKE_CURRENT_BINARY_DIR}/cmake-uninstall.cmake)
ENDIF()


#############################################################################
#### OS-DEPENDENT                                                        ####
#############################################################################

IF (CMAKE_SYSTEM_NAME MATCHES "Linux")
   MESSAGE(STATUS "${CMAKE_SYSTEM_NAME} supported")
ELSEIF (CMAKE_SYSTEM_NAME MATCHES "FreeBSD")
   MESSAGE(STATUS "${CMAKE_SYSTEM_NAME} supported")
ELSEIF (CMAKE_SYSTEM_NAME MATCHES "NetBSD")
   MESSAGE(STATUS "${CMAKE_SYSTEM_NAME} supported")
   IF (NOT DEFINED CMAKE_INSTALL_RPATH_USE_LINK_PATH)
      SET(CMAKE_INSTALL_RPATH_USE_LINK_PATH ON)
   ENDIF()
   IF (NOT DEFINED CMAKE_INSTALL_RPATH)
      SET(CMAKE_INSTALL_RPATH "${CMAKE_INSTALL_FULL_LIBDIR}")
   ENDIF()
ELSEIF (CMAKE_SYSTEM_NAME MATCHES "OpenBSD")
   MESSAGE(STATUS "${CMAKE_SYSTEM_NAME} supported")
ELSEIF (CMAKE_SYSTEM_NAME MATCHES "SunOS")
   MESSAGE(STATUS "${CMAKE_SYSTEM_NAME} supported")
   IF (NOT DEFINED CMAKE_INSTALL_RPATH_USE_LINK_PATH)
      SET(CMAKE_INSTALL_RPATH_USE_LINK_PATH ON)
   ENDIF()
   IF (NOT DEFINED CMAKE_INSTALL_RPATH)
      SET(CMAKE_INSTALL_RPATH "${CMAKE_INSTALL_FULL_LIBDIR}")
   ENDIF()
ELSEIF (CMAKE_SYSTEM_NAME MATCHES "GNU")
   MESSAGE(STATUS "${CMAKE_SYSTEM_NAME} supported")
ELSEIF (CMAKE_SYSTEM_NAME MATCHES "Darwin")
   MESSAGE(STATUS "${CMAKE_SYSTEM_NAME} supported")
   IF (NOT DEFINED CMAKE_INSTALL_RPATH_USE_LINK_PATH)
      SET(CMAKE_INSTALL_RPATH_USE_LINK_PATH ON)
   ENDIF()
   IF (NOT DEFINED CMAKE_INSTALL_RPATH)
      SET(CMAKE_INSTALL_RPATH "${CMAKE_INSTALL_FULL_LIBDIR}")
   ENDIF()
ELSEIF (CMAKE_SYSTEM_NAME MATCHES "Windows")
   MESSAGE(STATUS "${CMAKE_SYSTEM_NAME} supported")
   IF (MSVC)
      ADD_COMPILE_OPTIONS(/utf-8)
   ENDIF()
ELSE()
   MESSAGE(FATAL_ERROR "${CMAKE_SYSTEM_NAME} not supported (yet?)")
ENDIF()


#############################################################################
#### OPTIONS                                                             ####
#############################################################################

OPTION(WITH_STATIC_LIBRARIES  "Build static libraries"                         ON)
OPTION(WITH_SHARED_LIBRARIES  "Build shared libraries"                         ON)
OPTION(STATIC_BUILD           "Build statically-linked executables"            OFF)

OPTION(WITH_I18N              "Build with Internationalization (i18n) support" ON)

OPTION(WITH_EXAMPLE_PROGRAM1  "Include Example-Program 1"                      ON)
OPTION(WITH_EXAMPLE_PROGRAM2  "Include Example-Program 2"                      ON)
OPTION(WITH_EXAMPLE_SCRIPT1   "Include Example-Script 1"                       ON)
OPTION(WITH_EXAMPLE_SCRIPT2   "Include Example-Script 2"                       ON)
OPTION(WITH_EXAMPLES          "Include Examples"                               ON)

OPTION(WITH_LIBEXAMPLELIBRARY "Build Example Library (libexamplelibrary)"      OFF)

IF (WITH_EXAMPLE_PROGRAM2)
   SET(WITH_LIBEXAMPLELIBRARY ON)
ENDIF()

IF (WITH_LIBEXAMPLELIBRARY)
   IF ((NOT WITH_STATIC_LIBRARIES) AND (NOT WITH_SHARED_LIBRARIES))
      MESSAGE(FATAL_ERROR "Static (WITH_STATIC_LIBRARIES) or shared (WITH_SHARED_LIBRARIES) libraries must be enabled!")
   ENDIF()
   IF (STATIC_BUILD AND NOT WITH_STATIC_LIBRARIES)
      MESSAGE(FATAL_ERROR "STATIC_BUILD requires WITH_STATIC_LIBRARIES!")
   ENDIF()
ENDIF()


#############################################################################
#### CHECKS & LIBRARIES                                                  ####
#############################################################################

CHECK_C_SOURCE_COMPILES("
#include <stddef.h>
int main(void) {
   void *ptr = nullptr;
   (void)ptr;
   return 0;
}
" HAVE_C23_NULLPTR)
IF (HAVE_C23_NULLPTR)
   ADD_DEFINITIONS(-DHAVE_C23_NULLPTR)
ENDIF()

# ====== Windows: libgetopt =================================================
IF (WIN32 AND (WITH_EXAMPLE_PROGRAM1 OR WITH_EXAMPLE_PROGRAM2))
   FIND_PATH(GETOPT_INCLUDE_DIR NAMES getopt.h)
   FIND_LIBRARY(GETOPT_LIBRARY NAMES getopt libgetopt)
   IF ((GETOPT_LIBRARY) AND (GETOPT_INCLUDE_DIR))
      ADD_DEFINITIONS(-DHAVE_LIBGETOPT)
      MESSAGE(STATUS "Getopt library found:")
      MESSAGE(STATUS " GETOPT_LIBRARY:     ${GETOPT_LIBRARY}")
      MESSAGE(STATUS " GETOPT_INCLUDE_DIR: ${GETOPT_INCLUDE_DIR}")
   ELSE()
      MESSAGE(FATAL_ERROR
              "Cannot find Getopt library! Try:\n"
              " * Windows: vcpkg install getopt:x64-windows")
   ENDIF()
ENDIF()


#############################################################################
#### INTERNATIONALISATION (I18N)                                         ####
#############################################################################

IF (WITH_I18N)
   FIND_PACKAGE(Intl)
   IF (Intl_FOUND)
      MESSAGE(STATUS "Internationalization (i18n) support found:")
      MESSAGE(STATUS " Intl_INCLUDE_DIRS: ${Intl_INCLUDE_DIRS}")
      MESSAGE(STATUS " Intl_LIBRARIES:    ${Intl_LIBRARIES}")
      MESSAGE(STATUS " Version:           ${Intl_VERSION}")
   ELSE()
      MESSAGE(FATAL_ERROR
            "Cannot find Internationalization (i18n) support! Try:\n"
            " * Ubuntu/Debian: sudo apt install -y gettext libc6-dev\n"
            " * Fedora:        sudo dnf install -y gettext-devel\n"
            " * OpenSUSE:      sudo zypper install -y gettext-devel\n"
            " * Alpine:        sudo apk add gettext-dev\n"
            " * FreeBSD:       sudo pkg install -y gettext\n"
            " * NetBSD:        sudo pkgin -y install gettext\n"
            " * OpenBSD:       sudo pkg_add gettext-runtime gettext-tools\n"
            " * Solaris:       sudo pkg install gnu-gettext\n"
            " * Apple:         brew install gettext\n"
            " * Windows:       vcpkg install gettext[core,tools]:x64-windows\n")
   ENDIF()

   FIND_PROGRAM(XGETTEXT xgettext HINTS /usr/pkg/bin /usr/gnu/bin /opt/homebrew/opt/gettext/bin /usr/local/opt/gettext/bin)
   FIND_PROGRAM(MSGMERGE msgmerge HINTS /usr/pkg/bin /usr/gnu/bin /opt/homebrew/opt/gettext/bin /usr/local/opt/gettext/bin)
   FIND_PROGRAM(MSGFMT   msgfmt   HINTS /usr/pkg/bin /usr/gnu/bin /opt/homebrew/opt/gettext/bin /usr/local/opt/gettext/bin)

   IF (XGETTEXT AND MSGMERGE AND MSGFMT)
      MESSAGE(STATUS "GNU gettext support found:")

      EXECUTE_PROCESS(COMMAND ${XGETTEXT} --version
                      OUTPUT_VARIABLE XGETTEXT_OUTPUT
                      ERROR_QUIET OUTPUT_STRIP_TRAILING_WHITESPACE)
      STRING(REGEX MATCH "([0-9]+\\.[0-9]+\\.[0-9]+|[0-9]+\\.[0-9]+)" XGETTEXT_VERSION "${XGETTEXT_OUTPUT}")

      EXECUTE_PROCESS(COMMAND ${MSGMERGE} --version
                      OUTPUT_VARIABLE MSGMERGE_OUTPUT
                      ERROR_QUIET OUTPUT_STRIP_TRAILING_WHITESPACE)
      STRING(REGEX MATCH "([0-9]+\\.[0-9]+\\.[0-9]+|[0-9]+\\.[0-9]+)" MSGMERGE_VERSION "${MSGMERGE_OUTPUT}")

      EXECUTE_PROCESS(COMMAND ${MSGFMT} --version
                      OUTPUT_VARIABLE MSGFMT_OUTPUT
                      ERROR_QUIET OUTPUT_STRIP_TRAILING_WHITESPACE)
      STRING(REGEX MATCH "([0-9]+\\.[0-9]+\\.[0-9]+|[0-9]+\\.[0-9]+)" MSGFMT_VERSION "${MSGFMT_OUTPUT}")

      MESSAGE(STATUS " xgettext: ${XGETTEXT} (version ${XGETTEXT_VERSION})")
      MESSAGE(STATUS " msgmerge: ${MSGMERGE} (version ${MSGMERGE_VERSION})")
      MESSAGE(STATUS " msgfmt:   ${MSGFMT} (version ${MSGFMT_VERSION})")
   ENDIF()

   SET(GETTEXT_MIN_VERSION 0.19)
   IF ((NOT XGETTEXT) OR (NOT MSGMERGE) OR (NOT MSGFMT)       OR
       (XGETTEXT_VERSION VERSION_LESS ${GETTEXT_MIN_VERSION}) OR
       (MSGMERGE_VERSION VERSION_LESS ${GETTEXT_MIN_VERSION}) OR
       (MSGFMT_VERSION   VERSION_LESS ${GETTEXT_MIN_VERSION}))
      MESSAGE(FATAL_ERROR
              "Cannot find gettext tools >= ${GETTEXT_MIN_VERSION}! Try:\n"
              " * Ubuntu/Debian: sudo apt install -y gettext libc6-dev\n"
              " * Fedora:        sudo dnf install -y gettext-devel\n"
              " * OpenSUSE:      sudo zypper install -y gettext-devel\n"
              " * Alpine:        sudo apk add gettext-dev\n"
              " * FreeBSD:       sudo pkg install -y gettext\n"
              " * NetBSD:        sudo pkgin -y install gettext\n"
              " * OpenBSD:       sudo pkg_add gettext-runtime gettext-tools\n"
              " * Solaris:       sudo pkg install gnu-gettext\n"
              " * Apple:         brew install gettext\n"
              " * Windows:       vcpkg install gettext[core,tools]:x64-windows\n")
   ENDIF()

   ADD_DEFINITIONS(-DENABLE_NLS)
ENDIF()


#############################################################################
#### SUBDIRECTORIES                                                      ####
#############################################################################

ADD_SUBDIRECTORY(src)

IF (WITH_I18N)
   ADD_SUBDIRECTORY(po)
ENDIF()
