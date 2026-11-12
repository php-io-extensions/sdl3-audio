/*
 * sdl3_audio: 1:1 bindings of SDL 3's SDL_audio.h, on ext-sdl3's object model.
 * Functions, structs and constants keep their C names. Init, errors, properties
 * and IO streams are ext-sdl3's.
 */

#include "runtime.h"
#include "callbacks.h"
#include "ext/standard/info.h"

#ifdef SDL3_AUDIO_PROBES
bool sdl3_audio_probe_off(const char *id)
{
	const char *off = getenv("SDL3_AUDIO_PROBE_OFF");

	return off != NULL && strcmp(off, id) == 0;
}
#endif

PHP_MINIT_FUNCTION(sdl3_audio)
{
	sdl3_audio_register_SDL_audio(module_number);
	sdl3_audio_callbacks_minit();
#ifdef SDL3_AUDIO_PROBES
	REGISTER_BOOL_CONSTANT("SDL3_AUDIO_PROBES", true, CONST_PERSISTENT);
#endif

	return SUCCESS;
}

/* SDL must not call into this request's closures after it ends. */
PHP_RSHUTDOWN_FUNCTION(sdl3_audio)
{
	sdl3_audio_callbacks_rshutdown();
	return SUCCESS;
}

PHP_RINIT_FUNCTION(sdl3_audio)
{
#if defined(COMPILE_DL_SDL3_AUDIO) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	return SUCCESS;
}

PHP_MINFO_FUNCTION(sdl3_audio)
{
	int version = SDL_GetVersion();
	char decoded[32];

	snprintf(decoded, sizeof(decoded), "%d.%d.%d",
		version / 1000000, (version / 1000) % 1000, version % 1000);

	php_info_print_table_start();
	php_info_print_table_row(2, "sdl3_audio support", "enabled");
	php_info_print_table_row(2, "Version", PHP_SDL3_AUDIO_VERSION);
	php_info_print_table_row(2, "SDL version", decoded);
	php_info_print_table_end();
}

static const zend_module_dep sdl3_audio_deps[] = {
	ZEND_MOD_REQUIRED("sdl3")
	ZEND_MOD_END
};

zend_module_entry sdl3_audio_module_entry = {
	STANDARD_MODULE_HEADER_EX,
	NULL,
	sdl3_audio_deps,
	"sdl3_audio",
	NULL,
	PHP_MINIT(sdl3_audio),
	NULL,
	PHP_RINIT(sdl3_audio),
	PHP_RSHUTDOWN(sdl3_audio),
	PHP_MINFO(sdl3_audio),
	PHP_SDL3_AUDIO_VERSION,
	STANDARD_MODULE_PROPERTIES
};

#ifdef COMPILE_DL_SDL3_AUDIO
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(sdl3_audio)
#endif
