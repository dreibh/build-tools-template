// Build Tool Template Example Program
// Copyright (C) 2024-2027 by Thomas Dreibholz
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.
//
// Contact: thomas.dreibholz@gmail.com

#include "package-version.h"

#include <getopt.h>
#if defined(ENABLE_NLS)
#include <libintl.h>
#else
#define gettext(msgid) (msgid)
#endif
#include <locale.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if !defined(HAVE_C23_NULLPTR) && (!defined(__STDC_VERSION__) || (__STDC_VERSION__ < 202311L))
#define nullptr NULL
#endif


// ###### Version ###########################################################
#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 202000L)
[[ noreturn ]]
#endif
static void version(void)
{
   puts(PROJECT_PACKAGE);
   exit(0);
}


// ------ BEGIN-OF-USAGE-BLOCK ------
// ###### Usage #############################################################
#define HEADER(s)    "\x1b[4m" s "\x1b[0m"
#define CMD(s)       "\x1b[1m" s "\x1b[0m"
#define OPT(s)       "\x1b[1m" s "\x1b[0m"
#define ARG(s)       "\x1b[4m" s "\x1b[0m"
#define SYN(s)       "\x1b[1m" s "\x1b[0m"
#define PIPE         SYN(" | ")
#define ENTRY(s)     "\t" SYN("[") s SYN("]\n")

#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 202000L)
[[ noreturn ]]
#endif
static void usage(const char* program, const int exitCode)
{
   // TRANSLATORS: Text direction: LTR (Left-to-Right) or RTL (Right-to-Left)
   const bool rtl = (strcmp(gettext("LTR"), "RTL") == 0);
   const char* progname = strrchr(program, '/');
   char manpage[1024];
   snprintf(manpage, sizeof(manpage), "\x1b[1m%s\x1b[0m", (progname != NULL) ? progname + 1 : program);
   const char* homepage = (rtl ?
                              "\xe2\x80\x8e[\x1b[1m\x1b]8;;" PROJECT_HOMEPAGE_URL "\a" PROJECT_HOMEPAGE_URL "\a\x1b]8;;\a\x1b[0m]\xe2\x80\x8f" :
                              "[\x1b[1m\x1b]8;;" PROJECT_HOMEPAGE_URL "\a" PROJECT_HOMEPAGE_URL "\a\x1b]8;;\a\x1b[0m]");
   const char* repository = (rtl ?
                                "\xe2\x80\x8e[\x1b[1m\x1b]8;;" PROJECT_SOURCE_URL "\a" PROJECT_SOURCE_URL "\a\x1b]8;;\a\x1b[0m]\xe2\x80\x8f" :
                                "[\x1b[1m\x1b]8;;" PROJECT_SOURCE_URL "\a" PROJECT_SOURCE_URL "\a\x1b]8;;\a\x1b[0m]");

   // TRANSLATORS: Command-line syntax message prefix:
   // "Usage: <program> [options]".
   fprintf(stderr, HEADER("%s") "\n"
           CMD("%s\n")
           CMD("%s\n")
              ENTRY(OPT("-h") PIPE OPT("--help"))
           CMD("%s\n")
              ENTRY(OPT("-v") PIPE OPT("--version"))
           "\n",
           gettext("Usage:"), program, program, program);
   // TRANSLATORS: Informational message at the end of usage:
   // 1st %s = manpage name, 2nd %s = documentation URL, 3rd %s = repository URL
   fprintf(stderr, gettext("For further information, see the man page for %s, read the documentation at %s, examine the source code at %s, or consult your favourite LLM.\n"),
           manpage, homepage, repository);
   exit(exitCode);
}
// ------ END-OF-USAGE-BLOCK ------


// ###### Main program ######################################################
int main(int argc, char** argv)
{
   // ====== Initialise locale support ======================================
   if(setlocale(LC_ALL, "") == nullptr) {
      setlocale(LC_ALL, "C.UTF-8");
   }

   // ====== Initialise i18n support ========================================
#if defined(ENABLE_NLS)
#if !defined(_WIN32)
   const char* textdomaindir     = getenv("TEXTDOMAINDIR");
#else
   char*       textdomaindir     = nullptr;
   size_t      textdomaindirsize = 0;
   _dupenv_s(&textdomaindir, &textdomaindirsize, "TEXTDOMAINDIR");
#endif
   bindtextdomain("example-program1",
                  (((textdomaindir != nullptr) && (textdomaindir[0] != 0x00)) ?
                      textdomaindir : PROJECT_LOCALEDIR));
#if defined(_WIN32)
   if(textdomaindir != nullptr) {
      free(textdomaindir);
   }
#endif
   bind_textdomain_codeset("example-program1", "UTF-8");
   textdomain("example-program1");
#endif

   // ====== Handle arguments ===============================================
   static const struct option longOptions[] = {
      { "help",    no_argument, nullptr, 'h' },
      { "version", no_argument, nullptr, 'v' },
      { nullptr,   0,           nullptr, 0   }
   };

   int opt;
   int longIndex = 0;
   while((opt = getopt_long(argc, argv, "hv", longOptions, &longIndex)) != -1) {
      switch(opt) {
         case 'h':
            usage(argv[0], 0);
            break;
         case 'v':
            version();
            break;
         default:
            usage(argv[0], 1);
            break;
      }
   }
   if(optind < argc) {
      fprintf(stderr, gettext("ERROR: Unexpected argument: %s!\n"), argv[optind]);
      usage(argv[0], 1);
   }

   // ====== Hello World! ===================================================
   printf("%s\n", gettext("This is a test!"));

   return 0;
}
