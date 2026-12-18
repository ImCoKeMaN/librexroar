/* SPDX-License-Identifier: GPL-3.0-only */
#include <stdio.h>

#include "libretro_internal.h"

struct ram_case {
	const char *machine;
	unsigned ram_kb;
	bool supported;
};

int main(void) {
	static const struct ram_case cases[] = {
		{ "mc10", 2, true },
		{ "mc10", 4, true },
		{ "mc10", 20, true },
		{ "mc10", 512, false },
		{ "coco3", 128, true },
		{ "coco3", 512, true },
		{ "coco3", 1024, true },
		{ "coco3", 2048, true },
		{ "coco3p", 2048, true },
		{ "coco3", 64, false },
		{ "dragon32", 4, true },
		{ "dragon32", 64, true },
		{ "dragon32", 512, true },
		{ "dragon32", 2048, true },
		{ "dragon32", 1024, false },
		{ "dragon64", 16, true },
		{ "dragon64", 64, true },
		{ "dragon64", 512, true },
		{ "dragon64", 2048, true },
		{ "dragon64", 128, false },
		{ "coco", 64, true },
		{ "coco", 512, true },
		{ "coco", 2048, true },
		{ "cocous", 2048, true },
		{ "coco2b", 2048, true },
		{ "coco2bus", 2048, true },
		{ "coco", 128, false },
		{ NULL, 2048, false },
	};

	for (unsigned i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
		bool actual = libretro_options_machine_supports_ram(
			cases[i].machine, cases[i].ram_kb);
		if (actual != cases[i].supported) {
			fprintf(stderr,
				"RAM support mismatch: machine=%s ram=%u expected=%s actual=%s\n",
				cases[i].machine ? cases[i].machine : "(null)",
				cases[i].ram_kb,
				cases[i].supported ? "supported" : "unsupported",
				actual ? "supported" : "unsupported");
			return 1;
		}
	}
	return 0;
}
