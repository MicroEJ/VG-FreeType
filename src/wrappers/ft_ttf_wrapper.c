/*
 * C
 *
 * Copyright 2022-2026 MicroEJ Corp. This file has been modified and/or created by MicroEJ Corp.
 *
 * This file is part of the FreeType project, and may only be used,
 * modified, and distributed under the terms of the FreeType project
 * license, LICENSE.TXT.  By continuing to use, modify, or distribute
 * this file you indicate that you have read the license and
 * understand and accept it fully.
 *
 * Build: 7E4D1F7C
 */

/**
 * @file
 * @brief MicroEJ Freetype wrapper on freetype c files
 * @author MicroEJ Developer Team
 * @version 5.1.1
 */

#include "vg_configuration.h"
#if defined(VG_FEATURE_FONT) &&                                                                            \
	((defined(VG_FEATURE_FONT_FREETYPE_VECTOR) && (VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_VECTOR)) || \
	(defined(VG_FEATURE_FONT_FREETYPE_BITMAP) && (VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_BITMAP)))

#if defined VG_FEATURE_FREETYPE_TTF && (VG_FEATURE_FREETYPE_TTF == 1)
#include "../../thirdparty/freetype/src/truetype/truetype.c"
#endif // VG_FEATURE_FREETYPE_TTF

#endif // VG_FEATURE_FONT
