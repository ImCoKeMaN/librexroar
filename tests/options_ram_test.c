/* SPDX-License-Identifier: GPL-3.0-only */
#include <stdio.h>
#include <string.h>

#include "libretro_internal.h"

struct ram_case {
	const char *machine;
	unsigned ram_kb;
	bool supported;
};

static const char *auto_run_option;

const struct retro_core_option_value *libretro_input_action_values(void) {
	static const struct retro_core_option_value values[] = {
		{ NULL, NULL },
	};
	return values;
}

static bool option_environment(unsigned command, void *data) {
	if (command != RETRO_ENVIRONMENT_GET_VARIABLE || !data)
		return false;
	struct retro_variable *variable = data;
	if (strcmp(variable->key, "xroar_disk_auto_run_program") != 0)
		return false;
	variable->value = auto_run_option;
	return true;
}

static bool check_auto_run_option(const char *value, int expected) {
	auto_run_option = value;
	int actual = libretro_options_disk_auto_run_program();
	if (actual != expected) {
		fprintf(stderr,
			"Auto-run option mismatch: value=%s expected=%d actual=%d\n",
			value ? value : "(null)", expected, actual);
		return false;
	}
	return true;
}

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
	libretro_options_set_environment(option_environment);
	return check_auto_run_option(NULL, -1) &&
	       check_auto_run_option("Off", -1) &&
	       check_auto_run_option("Auto BASIC (only if one)", 0) &&
	       check_auto_run_option("BASIC File 9", 9) &&
	       check_auto_run_option("Auto BIN (only if one)", 10) &&
	       check_auto_run_option("BIN File 1", 11) &&
	       check_auto_run_option("BIN File 10", -1) ?
	       0 : 1;
}
