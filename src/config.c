#include <libexu.h>

const char* const EXU_VERSION = "1.0.0";

const char* const EXU_BRANDING =
	"\n"
	"   .d88b.  888  888 888  888   Exurge v1.0.0\n"
	"  d8P  Y8b `Y8bd8P' 888  888   Copyright (c) 2027, C-777\n"
	"  88888888   X88K   888  888\n"
	"  Y8b.     .d8\"\"8b. Y88b 888   This program may be freely redistributed under\n"
	"   \"Y8888  888  888  \"Y88888   the terms of the GNU GPLv3.\n"
	"\n";

void branding(void) {
	puts(EXU_BRANDING);
	exit(0);
}
