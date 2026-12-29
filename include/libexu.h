#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define APIENTRY __attribute__((noreturn))

extern const char* const EXU_VERSION;
extern const char* const EXU_BRANDING;

extern APIENTRY void usage(void);
extern APIENTRY void branding(void);
extern APIENTRY void search_main(int argc, char *argv[]);
extern APIENTRY void query_main(int argc, char *argv[]);
extern APIENTRY void depcheck_main(int argc, char *argv[]);
extern APIENTRY void binpkg_main(int argc, char *argv[]);
extern APIENTRY void config_main(int argc, char *argv[]);
extern APIENTRY void remove_main(int argc, char *argv[]);
extern APIENTRY void database_main(int argc, char *argv[]);
extern APIENTRY void upgrade_main(int argc, char *argv[]);

static inline bool hasopt(char* argv[], const char* opt) {
	return strncmp(argv[1], opt, 2) == 0;
}
static inline bool haslongopt(char* argv[], const char* longopt) {
	return strcmp(argv[1], longopt) == 0;
}
