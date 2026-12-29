#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <stdbool.h>
#include <libexu.h>
#define EXU_PATH "./"

static bool haslongopt(char* argv[], const char* longopt);
static bool hasopt(char* argv[], const char* opt);

#include <libexu.h>
#define EXU_COMMANDS(X) \
	X(query,    "-Q", "[options] <package(s)>") \
	X(remove,   "-R", "[options] <package(s)>") \
	X(config,   "-c", "<options> [package]") \
	X(search,   "-s", "<options> [keywords]") \
	X(database, "-D", "") \
	X(binpkg,   "-G", "") \
	X(depcheck, "-T", "") \
	X(upgrade,  "-U", "") \

#define APPEND(NAME, SHORT, DESC) \
	"    exu {" SHORT " --" #NAME "}\t" DESC "\n"
void usage(void) {
	puts(
		"usage:  exu <operation> [...]\n"
		"operations:\n"
		EXU_COMMANDS(APPEND)
		"    exu {   --version}\n\n"
		"use 'exu {-h --help}' with an operation for available options"
	);
	exit(0);
}

int main(int argc, char *argv[]) {
	setenv("EXUDB", "sysroot/var/db/exurge", /* replace: */ true);
	setenv("PKGDB", "sysroot/var/db/exurge/pkg", /* replace: */ true);

	if (argc < 2 || hasopt(argv, "-h") || haslongopt(argv, "--help")) usage();
	if (haslongopt(argv, "--version")) branding();

	if (hasopt(argv, "-s") || haslongopt(argv, "--search"))
		search_main(argc, argv);
	else if (hasopt(argv, "-Q") || haslongopt(argv, "--query"))
		query_main(argc, argv);
	else if (hasopt(argv, "-T") || haslongopt(argv, "--depcheck"))
		depcheck_main(argc, argv);
	else if (hasopt(argv, "-G") || haslongopt(argv, "--binpkg"))
		binpkg_main(argc, argv);
	else if (hasopt(argv, "-c") || haslongopt(argv, "--config") || haslongopt(argv, "--configure"))
		config_main(argc, argv);
	else if (hasopt(argv, "-R") || haslongopt(argv, "--remove"))
		remove_main(argc, argv);
	else if (hasopt(argv, "-D") || haslongopt(argv, "--database"))
		database_main(argc, argv);
	else upgrade_main(argc, argv);
	perror("execv");
	return 1;
}

#define FALLBACK(NAME, SHORT, _) \
__attribute__((weak)) \
void NAME##_main(int argc, char *argv[]) { \
	(void) argc; \
	execv(EXU_PATH "e" #NAME, argv); \
	exit(1); \
}

EXU_COMMANDS(FALLBACK)
