/****************************************************************************
 *
 * ftmemory.c
 *
 *   ANSI-specific FreeType low-level memory interface (body).
 *   This file is a sub part of ftsystem.c
 *
 * Copyright 2021-2026 MicroEJ Corp. This file has been modified and/or created by MicroEJ Corp.
 *
 * This file is part of the FreeType project, and may only be used,
 * modified, and distributed under the terms of the FreeType project
 * license, LICENSE.TXT.  By continuing to use, modify, or distribute
 * this file you indicate that you have read the license and
 * understand and accept it fully.
 *
 * Build: 7E4D1F7C
 */

// MISRA C:2012 rules 5.9 and 21.6 deviation: the logger of the VEE Port Essentials defines a static log level
// in the file that defines the log module, and prints through VEEPORT_PRINTF, which is printf unless the BSP sets it.
// cppcheck-suppress-file [misra-c2012-5.9] logger of the VEE Port Essentials
// cppcheck-suppress-file [misra-c2012-21.6] logger of the VEE Port Essentials

  /**************************************************************************
   *
   * This file contains the default interface used by FreeType to access
   * low-level, i.e. memory management, i/o access as well as thread
   * synchronisation.  It can be replaced by user-specific routines if
   * necessary.
   *
   */


#include <inttypes.h>
#include <ft2build.h>
#include FT_CONFIG_CONFIG_H
#include <freetype/ftsystem.h>
#include <freetype/fttypes.h>

#include <BESTFIT_ALLOCATOR.h>

#include "vg_helper.h"
#include "vg_configuration.h"
#include "vg_freetype_log.h"

VG_FREETYPE_LOG_DEFINE_MODULE()

  /**************************************************************************
   *
   *                      MEMORY MANAGEMENT INTERFACE
   *
   */

  /**************************************************************************
   *
   * It is not necessary to do any error checking for the
   * allocation-related functions.  This will be done by the higher level
   * routines like ft_mem_alloc() or ft_mem_realloc().
   *
   */

static BESTFIT_ALLOCATOR freetype_allocator;

#ifdef MICROVG_MONITOR_HEAP
static uint32_t current_heap_size = 0;
#endif

  /**************************************************************************
   *
   * @Function:
   *   ft_alloc
   *
   * @Description:
   *   The memory allocation function.
   *
   * @Input:
   *   memory ::
   *     A pointer to the memory object.
   *
   *   size ::
   *     The requested size in bytes.
   *
   * @Return:
   *   The address of newly allocated block.
   */
  FT_CALLBACK_DEF( void* )
  ft_alloc_mej( FT_Memory  memory,
            long       size )
  {
    // cppcheck-suppress [uselessAssignmentPtrArg, unreadVariable] FT_UNUSED of FreeType assigns the parameter to itself
    // cppcheck-suppress [selfAssignment, misra-c2012-17.8] FT_UNUSED of FreeType assigns the parameter to itself
    FT_UNUSED( memory );

    void* ptr = BESTFIT_ALLOCATOR_allocate(&freetype_allocator, size);

	#ifdef MICROVG_MONITOR_HEAP
    if(NULL != ptr) {
		current_heap_size += (uint32_t)size;
		VG_FREETYPE_LOG_INFO("FT Heap - alloc -> size= %" PRIu32, current_heap_size);
    }
	#endif

    if (NULL == ptr) {
        VG_FREETYPE_LOG_ERROR("FreeType heap: cannot allocate %ld bytes", size);
    }

    return ptr;
  }


  /**************************************************************************
   *
   * @Function:
   *   ft_realloc
   *
   * @Description:
   *   The memory reallocation function.
   *
   * @Input:
   *   memory ::
   *     A pointer to the memory object.
   *
   *   cur_size ::
   *     The current size of the allocated memory block.
   *
   *   new_size ::
   *     The newly requested size in bytes.
   *
   *   block ::
   *     The current address of the block in memory.
   *
   * @Return:
   *   The address of the reallocated memory block.
   */
  FT_CALLBACK_DEF( void* )
  ft_realloc_mej( FT_Memory  memory,
              long       cur_size,
              long       new_size,
              void*      block )
  {
    // cppcheck-suppress [uselessAssignmentPtrArg, unreadVariable] FT_UNUSED of FreeType assigns the parameter to itself
    // cppcheck-suppress [selfAssignment, misra-c2012-17.8] FT_UNUSED of FreeType assigns the parameter to itself
    FT_UNUSED( memory );

    void* _pNewBock = block;

    if ( new_size > cur_size ) {
        _pNewBock = BESTFIT_ALLOCATOR_allocate(&freetype_allocator, new_size);

        if (_pNewBock != NULL) {
            (void)memcpy(_pNewBock, block, cur_size);
            BESTFIT_ALLOCATOR_free(&freetype_allocator, block);
        } else {
            VG_FREETYPE_LOG_ERROR("FreeType heap: cannot reallocate %ld bytes", new_size);
        }
    }

	#ifdef MICROVG_MONITOR_HEAP
	if (NULL != _pNewBock) {
		current_heap_size -= (uint32_t)cur_size;
		current_heap_size += (uint32_t)new_size;

		VG_FREETYPE_LOG_INFO("FT Heap - realloc -> size= %" PRIu32, current_heap_size);
	}
	#endif

    return _pNewBock;
}

  /**************************************************************************
   *
   * @Function:
   *   ft_free
   *
   * @Description:
   *   The memory release function.
   *
   * @Input:
   *   memory ::
   *     A pointer to the memory object.
   *
   *   block ::
   *     The address of block in memory to be freed.
   */
  FT_CALLBACK_DEF( void )
  ft_free_mej( FT_Memory  memory,
           void*      block )
  {
    // cppcheck-suppress [uselessAssignmentPtrArg, unreadVariable] FT_UNUSED of FreeType assigns the parameter to itself
    // cppcheck-suppress [selfAssignment, misra-c2012-17.8] FT_UNUSED of FreeType assigns the parameter to itself
    FT_UNUSED( memory );

	#ifdef MICROVG_MONITOR_HEAP
    // cppcheck-suppress [misra-c2012-11.5] the best fit allocator writes a 32-bit header before each block
    const uint32_t * header = (const uint32_t *) block;
	current_heap_size -= header[-1] & 0x7FFFFFFFu;
	VG_FREETYPE_LOG_INFO("FT Heap - free -> size= %" PRIu32, current_heap_size);
	#endif

    BESTFIT_ALLOCATOR_free(&freetype_allocator, block);
  }

  /* documentation is in ftobjs.h */

  // cppcheck-suppress-begin [misra-c2012-5.5] the wrapper renames the memory functions of the ftsystem.c of FreeType
  FT_BASE_DEF( FT_Memory )
  FT_New_Memory( void )
  {
  // cppcheck-suppress-end [misra-c2012-5.5]
    static struct FT_MemoryRec_  memory;

    /* The allocator is 32-bit oriented: its heap must start on a word boundary. */
    static uint32_t _ft_heap[(VG_FEATURE_FREETYPE_HEAP_SIZE + 3) / 4];
    // cppcheck-suppress [misra-c2012-11.4] the best fit allocator takes the heap bounds as integers
    const uintptr_t heap_start = (uintptr_t)&_ft_heap[0];
    const uintptr_t heap_end = heap_start + sizeof(_ft_heap);

    memory.user    = NULL;
    memory.alloc   = ft_alloc_mej;
    memory.realloc = ft_realloc_mej;
    memory.free    = ft_free_mej;

    BESTFIT_ALLOCATOR_new(&freetype_allocator);
    BESTFIT_ALLOCATOR_initialize(&freetype_allocator, (int32_t)heap_start, (int32_t)heap_end);

    return &memory;
  }

  /* documentation is in ftobjs.h */

  // cppcheck-suppress-begin [misra-c2012-5.5] the wrapper renames the memory functions of the ftsystem.c of FreeType
  FT_BASE_DEF( void )
  FT_Done_Memory( FT_Memory  memory )
  {
  // cppcheck-suppress-end [misra-c2012-5.5]
    // cppcheck-suppress [uselessAssignmentPtrArg, unreadVariable] FT_UNUSED of FreeType assigns the parameter to itself
    // cppcheck-suppress [selfAssignment, misra-c2012-17.8] FT_UNUSED of FreeType assigns the parameter to itself
    FT_UNUSED( memory );
  }

/* END */
