/**
 * Floods the terminal with characters
 * The code is self explanatory
 */

#include "ansicolors.h"
#include "array.h"
#include "random.h"

/* I am not dealing with Windows quirks for ANSI color codes */
#ifdef _WIN32
#	define isatty(x) 0
#else
#	include <unistd.h>
#endif

#include <stdio.h>

/**
 * 1 = Bad input
 * 2 = Random seeding error
 */
int main(int argc, char* argv[]) {
	/* Variables */
	const char* argumentLookupTable[4];
	int STDERR_TTY, i, whitespace;

	strarrcpy(argumentLookupTable, sizeof(argumentLookupTable) / sizeof(argumentLookupTable[0]),
		/** Printing modifiers */
		"--no-whitespace",
		"--only-whitespace",
		/** Misc */
		"--help",
		"--version"
	);
	STDERR_TTY = isatty(STDERR_FILENO);
	whitespace = 0;
	/* Read arguments */
	for (i = 1; i < argc; ++i) {
		int lookup;

		lookup = findIndexOfString(
			argumentLookupTable,
			sizeof(argumentLookupTable) / sizeof(argumentLookupTable[0]),
			argv[i]
		);
		switch (lookup) {
			/** Same order as in argumentLookupTable */
			case 0: {
				whitespace = 1;
				break;
			}
			case 1: {
				whitespace = 2;
				break;
			}

			case 2: {
				printf("%s%s%s",
					"Usage: ", argv[0], " [arguments]\n"
					"Infinitely print random letters.\n"
					"No arguments will print letters.\n\n"
					"List of arguments:\n"
					"Modifies printing\n"
					"  --no-whitespace    Does not print spaces, newlines or tabs.\n"
					"  --only-whitespace  Only prints newlines.\n"
					"Miscellaneous\n"
					"  --help             Prints this screen.\n"
					"  --version          Prints version.\n"
				);
				return 0;
			}
			case 3: {
				puts(
					"Print Random Crap " PROJECT_VER "\n\n"
					"Copyright (c) 2026 MrSaturnIdk.\n"
					"Licensed under the AGPL-3.0-or-later.\n\n"
					"Source code hosted at <" HOMEPAGE ">."
				);
				return 0;
			}
			default: {
				fprintf(stderr, "%s: %serror:%s %sunrecognized argument '%s'%s\n",
					argv[0],
					STDERR_TTY ? ANSI_BOLD ANSI_RED : "",
					STDERR_TTY ? ANSI_RESET : "",
					STDERR_TTY ? ANSI_BOLD : "",
					argv[i],
					STDERR_TTY ? ANSI_RESET : ""
				);
				fprintf(stderr, "%s: %snote:%s %ssee '%s --help' for details%s\n",
					argv[0],
					STDERR_TTY ? ANSI_BOLD ANSI_GRAY : "",
					STDERR_TTY ? ANSI_RESET : "",
					STDERR_TTY ? ANSI_BOLD : "",
					argv[0],
					STDERR_TTY ? ANSI_RESET : ""
				);
				return 1;
			}
		}
	}

	/* Check seed fail */
	if (!getRandomAsciiChar(whitespace)) {
#		ifdef _WIN32
		fprintf(stderr, "%s: error: failed to get time\n", argv[0]);
#		else
		fprintf(stderr,"%s: %serror:%s %sfailed to read /dev/urandom and get time%s\n",
			argv[0],
			STDERR_TTY ? ANSI_BOLD ANSI_RED : "",
			STDERR_TTY ? ANSI_RESET : "",
			STDERR_TTY ? ANSI_BOLD : "",
			STDERR_TTY ? ANSI_RESET : ""
		);
#		endif
		return 2;
	}

	/* Actual loop */
	for (;;) {
		putchar(getRandomAsciiChar(whitespace));
		fflush(stdout);
	}
}
