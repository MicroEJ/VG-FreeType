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
 * @brief Log macros of the FreeType C module.
 * @author MicroEJ Developer Team
 * @version 5.1.1
 */

#ifndef VG_FREETYPE_LOG_H
#define VG_FREETYPE_LOG_H

#include "vg_freetype_configuration.h"
#include "ui_log.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Name of the FreeType log module: a C identifier, not a string.
 */
#ifndef VG_FREETYPE_LOG_MODULE_NAME
#define VG_FREETYPE_LOG_MODULE_NAME freetype
#endif

/**
 * @brief Defines the log module, once in the C module, in its main source file.
 */
#define VG_FREETYPE_LOG_DEFINE_MODULE() UI_LOG_DEFINE(VG_FREETYPE_LOG_MODULE_NAME, VG_FREETYPE_LOG_LEVEL)

/**
 * @brief Declares the log module, once at the top of each other source file that logs.
 */
#define VG_FREETYPE_LOG_DECLARE_MODULE() UI_LOG_DECLARE(VG_FREETYPE_LOG_MODULE_NAME, VG_FREETYPE_LOG_LEVEL)

/**
 * @brief Logs an error. The format has no trailing newline.
 */
#if VG_FREETYPE_LOG_LEVEL >= 1U
#define VG_FREETYPE_LOG_ERROR(...) UI_LOG_ERROR_PRINT(VG_FREETYPE_LOG_MODULE_NAME, __VA_ARGS__)
#else
#define VG_FREETYPE_LOG_ERROR(...)
#endif

/**
 * @brief Logs a warning. The format has no trailing newline.
 */
#if VG_FREETYPE_LOG_LEVEL >= 2U
#define VG_FREETYPE_LOG_WARNING(...) UI_LOG_WARNING_PRINT(VG_FREETYPE_LOG_MODULE_NAME, __VA_ARGS__)
#else
#define VG_FREETYPE_LOG_WARNING(...)
#endif

/**
 * @brief Logs an informative message. The format has no trailing newline.
 */
#if VG_FREETYPE_LOG_LEVEL >= 3U
#define VG_FREETYPE_LOG_INFO(...) UI_LOG_INFO_PRINT(VG_FREETYPE_LOG_MODULE_NAME, __VA_ARGS__)
#else
#define VG_FREETYPE_LOG_INFO(...)
#endif

/**
 * @brief Logs a debug message. The format has no trailing newline.
 */
#if VG_FREETYPE_LOG_LEVEL >= 4U
#define VG_FREETYPE_LOG_DEBUG(...) UI_LOG_DEBUG_PRINT(VG_FREETYPE_LOG_MODULE_NAME, __VA_ARGS__)
#else
#define VG_FREETYPE_LOG_DEBUG(...)
#endif

#ifdef __cplusplus
}
#endif

#endif // VG_FREETYPE_LOG_H
