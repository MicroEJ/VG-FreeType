/*
 * C
 *
 * Copyright 2026 MicroEJ Corp. This file has been modified and/or created by MicroEJ Corp.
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
 * @brief FreeType C module for MicroVG. Provides the level of the log module of the C module.
 * @author MicroEJ Developer Team
 * @version 5.1.1
 */

#ifndef VG_FREETYPE_CONFIGURATION_H
#define VG_FREETYPE_CONFIGURATION_H

#ifdef __cplusplus
extern "C" {
#endif

// -----------------------------------------------------------------------------
// Includes
// -----------------------------------------------------------------------------

// Include VEE Port User configuration file
#if defined __has_include
	#if __has_include("veeport_configuration.h")
		#include "veeport_configuration.h"
	#endif // __has_include("veeport_configuration.h")
#else
// Ensure 'veeport_configuration.h' exists in your project for custom configurations.
	#include "veeport_configuration.h"
#endif // defined __has_include

// -----------------------------------------------------------------------------
// Log Options
// -----------------------------------------------------------------------------

/**
 * @brief Level of the FreeType log module: one of the VEEPORT_LOGGER_LEVEL_* values of the VEE Port
 * Essentials logger.
 */
#ifndef VG_FREETYPE_LOG_LEVEL
#define VG_FREETYPE_LOG_LEVEL 2
#endif

// -----------------------------------------------------------------------------
// EOF
// -----------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif // VG_FREETYPE_CONFIGURATION_H
