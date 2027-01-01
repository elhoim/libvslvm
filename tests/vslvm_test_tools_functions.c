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

#include <common.h>
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#if defined( WINAPI ) && !defined( __CYGWIN__ )
#include <io.h>

#define vslvm_test_tools_dup( descriptor )		_dup( descriptor )
#define vslvm_test_tools_dup2( descriptor, other )	_dup2( descriptor, other )
#define vslvm_test_tools_fileno( stream )		_fileno( stream )

#else
#define vslvm_test_tools_dup( descriptor )		dup( descriptor )
#define vslvm_test_tools_dup2( descriptor, other )	dup2( descriptor, other )
#define vslvm_test_tools_fileno( stream )		fileno( stream )

#endif /* defined( WINAPI ) && !defined( __CYGWIN__ ) */

#include "vslvm_test_tools_functions.h"

/* Copies of the descriptors of stdout and stderr
 * these are kept open, so that close is not called while testing
 */
static int vslvm_test_tools_stdout_descriptor = -1;
static int vslvm_test_tools_stderr_descriptor = -1;

/* Redirects stdout and stderr to a stream
 * Returns 1 if successful or -1 on error
 */
int vslvm_test_tools_redirect_output(
     FILE *stream )
{
	fflush(
	 stdout );

	fflush(
	 stderr );

	if( vslvm_test_tools_stdout_descriptor == -1 )
	{
		vslvm_test_tools_stdout_descriptor = vslvm_test_tools_dup(
		                                      1 );

		vslvm_test_tools_stderr_descriptor = vslvm_test_tools_dup(
		                                      2 );
	}
	if( ( vslvm_test_tools_stdout_descriptor == -1 )
	 || ( vslvm_test_tools_stderr_descriptor == -1 )
	 || ( vslvm_test_tools_dup2(
	       vslvm_test_tools_fileno(
	        stream ),
	       1 ) == -1 )
	 || ( vslvm_test_tools_dup2(
	       vslvm_test_tools_fileno(
	        stream ),
	       2 ) == -1 ) )
	{
		return( -1 );
	}
	return( 1 );
}

/* Restores stdout and stderr
 */
void vslvm_test_tools_restore_output(
      void )
{
	fflush(
	 stdout );

	fflush(
	 stderr );

	vslvm_test_tools_dup2(
	 vslvm_test_tools_stdout_descriptor,
	 1 );

	vslvm_test_tools_dup2(
	 vslvm_test_tools_stderr_descriptor,
	 2 );
}

/* Reads the output from the start of a stream into an end-of-string terminated string
 */
void vslvm_test_tools_read_output(
      FILE *stream,
      char *output,
      size_t output_size )
{
	size_t read_count = 0;

	rewind(
	 stream );

	read_count = file_stream_read(
	              stream,
	              output,
	              output_size - 1 );

	output[ read_count ] = 0;
}

/* Calculates the LVM2 weak CRC-32 checksum of a buffer
 * Returns the checksum value
 */
static uint32_t vslvm_test_tools_calculate_checksum(
                 const uint8_t *buffer,
                 size_t size )
{
	size_t buffer_offset = 0;
	uint32_t checksum    = 0xf597a6cfUL;
	uint8_t bit_iterator = 0;

	for( buffer_offset = 0;
	     buffer_offset < size;
	     buffer_offset++ )
	{
		checksum ^= buffer[ buffer_offset ];

		for( bit_iterator = 0;
		     bit_iterator < 8;
		     bit_iterator++ )
		{
			if( ( checksum & 1 ) != 0 )
			{
				checksum = 0xedb88320UL ^ ( checksum >> 1 );
			}
			else
			{
				checksum >>= 1;
			}
		}
	}
	return( checksum );
}

/* Creates a synthetic LVM2 image file with a single logical volume
 * Returns 1 if successful or -1 on error
 */
int vslvm_test_tools_create_file(
     const char *filename )
{
	const char *metadata_text =
		"vg0 {\n"
		"extent_size = 128\n"
		"physical_volumes {\n"
		"pv0 {\n"
		"dev_size = 144\n"
		"pe_start = 16\n"
		"pe_count = 1\n"
		"}\n"
		"}\n"
		"logical_volumes {\n"
		"lv0 {\n"
		"segment1 {\n"
		"start_extent = 0\n"
		"extent_count = 1\n"
		"stripe_count = 1\n"
		"stripes = [\n"
		"\"pv0\", 0\n"
		"]\n"
		"}\n"
		"}\n"
		"}\n"
		"}\n";

	FILE *stream         = NULL;
	uint8_t *image_data  = NULL;
	size_t image_offset  = 0;
	size_t metadata_size = 0;
	size_t write_count   = 0;
	uint32_t checksum    = 0;
	int result           = -1;

	image_data = (uint8_t *) memory_allocate(
	                          VSLVM_TEST_TOOLS_IMAGE_SIZE );

	if( image_data == NULL )
	{
		return( -1 );
	}
	memory_set(
	 image_data,
	 0,
	 VSLVM_TEST_TOOLS_IMAGE_SIZE );

	/* The physical volume label in the second sector
	 */
	memory_copy(
	 &( image_data[ 512 ] ),
	 "LABELONE",
	 8 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 532 ] ),
	 32 );

	memory_copy(
	 &( image_data[ 536 ] ),
	 "LVM2 001",
	 8 );

	/* A data area at offset 8192 and a metadata area at offset 4096 of size 4096
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 584 ] ),
	 (uint64_t) 8192 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 616 ] ),
	 (uint64_t) 4096 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 624 ] ),
	 (uint64_t) 4096 );

	checksum = vslvm_test_tools_calculate_checksum(
	            &( image_data[ 532 ] ),
	            512 - 20 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 528 ] ),
	 checksum );

	/* The metadata area header with a single raw location descriptor
	 */
	metadata_size = narrow_string_length(
	                 metadata_text );

	memory_copy(
	 &( image_data[ 4608 ] ),
	 metadata_text,
	 metadata_size );

	memory_copy(
	 &( image_data[ 4100 ] ),
	 "\x20LVM2\x20x[5A%r0N*>",
	 16 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4116 ] ),
	 1 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 4120 ] ),
	 (uint64_t) 4096 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 4128 ] ),
	 (uint64_t) 4096 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 4136 ] ),
	 (uint64_t) 512 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 4144 ] ),
	 (uint64_t) metadata_size );

	checksum = vslvm_test_tools_calculate_checksum(
	            &( image_data[ 4608 ] ),
	            metadata_size );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4152 ] ),
	 checksum );

	checksum = vslvm_test_tools_calculate_checksum(
	            &( image_data[ 4100 ] ),
	            508 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4096 ] ),
	 checksum );

	/* The data of the logical volume
	 */
	for( image_offset = 8192;
	     image_offset < VSLVM_TEST_TOOLS_IMAGE_SIZE;
	     image_offset++ )
	{
		image_data[ image_offset ] = (uint8_t) ( image_offset % 251 );
	}
	stream = file_stream_open(
	          filename,
	          FILE_STREAM_BINARY_OPEN_WRITE );

	if( stream != NULL )
	{
		write_count = file_stream_write(
		               stream,
		               image_data,
		               VSLVM_TEST_TOOLS_IMAGE_SIZE );

		if( ( file_stream_close(
		       stream ) == 0 )
		 && ( write_count == VSLVM_TEST_TOOLS_IMAGE_SIZE ) )
		{
			result = 1;
		}
	}
	memory_free(
	 image_data );

	return( result );
}

