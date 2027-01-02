/*
 * Functions for testing the tools
 *
 * Copyright (C) 2014-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#if !defined( _VSLVM_TEST_TOOLS_FUNCTIONS_H )
#define _VSLVM_TEST_TOOLS_FUNCTIONS_H

#include <common.h>
#include <file_stream.h>
#include <types.h>

#if defined( __cplusplus )
extern "C" {
#endif

/* The size of the synthetic image and of its logical volume
 */
#define VSLVM_TEST_TOOLS_IMAGE_SIZE				73728
#define VSLVM_TEST_TOOLS_IMAGE_LOGICAL_VOLUME_SIZE		65536

int vslvm_test_tools_create_file(
     const char *filename );

int vslvm_test_tools_redirect_output(
     FILE *stream );

void vslvm_test_tools_restore_output(
      void );

void vslvm_test_tools_read_output(
      FILE *stream,
      char *output,
      size_t output_size );

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _VSLVM_TEST_TOOLS_FUNCTIONS_H ) */

