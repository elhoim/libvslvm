/*
 * Tools vslvminfo program test program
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

/* The main function of vslvminfo is built under another name, set by the preprocessor
 * flags of this program, which must not apply to the main function of the test
 */
#undef main
#undef wmain

#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_STRING_H ) || defined( WINAPI )
#include <string.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "vslvm_test_function_hooks.h"
#include "vslvm_test_libcerror.h"
#include "vslvm_test_macros.h"
#include "vslvm_test_memory.h"
#include "vslvm_test_rwlock.h"
#include "vslvm_test_tools_functions.h"
#include "vslvm_test_unused.h"

#include "../vslvmtools/info_handle.h"
#include "../vslvmtools/vslvmtools_getopt.h"
#include "../vslvmtools/vslvmtools_signal.h"

extern info_handle_t *vslvminfo_info_handle;
extern int vslvminfo_abort;

void vslvminfo_signal_handler(
      vslvmtools_signal_t signal );

int vslvm_test_vslvminfo_main(
     int argc,
     system_character_t * const argv[] );

/* The output of the last run of the main function
 */
static char vslvm_test_output[ 4096 ];

#if defined( HAVE_VSLVM_TEST_MEMORY )

/* The number of allocations the main function can do before malloc fails
 */
static int vslvm_test_main_malloc_attempts_before_fail = -1;

#endif

/* Runs the vslvminfo main function with up to 4 arguments
 * Returns the exit status
 */
static int vslvm_test_tools_vslvminfo_run(
            int number_of_arguments,
            const system_character_t *argument1,
            const system_character_t *argument2,
            const system_character_t *argument3,
            const system_character_t *argument4 )
{
	FILE *output_stream = NULL;
	int result          = -1;
	system_character_t *arguments[ 6 ];

	arguments[ 0 ] = (system_character_t *) _SYSTEM_STRING( "vslvminfo" );
	arguments[ 1 ] = (system_character_t *) argument1;
	arguments[ 2 ] = (system_character_t *) argument2;
	arguments[ 3 ] = (system_character_t *) argument3;
	arguments[ 4 ] = (system_character_t *) argument4;
	arguments[ 5 ] = NULL;

	arguments[ number_of_arguments + 1 ] = NULL;

	/* Restart the parsing of the options
	 */
	optind = 1;

	output_stream = tmpfile();

	if( output_stream == NULL )
	{
		return( -1 );
	}
	if( vslvm_test_tools_redirect_output(
	     output_stream ) == 1 )
	{
#if defined( HAVE_VSLVM_TEST_MEMORY )
		/* Only the allocations of the main function are made to fail
		 */
		vslvm_test_malloc_attempts_before_fail = vslvm_test_main_malloc_attempts_before_fail;
#endif
		result = vslvm_test_vslvminfo_main(
		          number_of_arguments + 1,
		          arguments );
	}
	vslvm_test_tools_restore_output();

	/* Keep the output to check it
	 */
	vslvm_test_tools_read_output(
	 output_stream,
	 vslvm_test_output,
	 sizeof( vslvm_test_output ) );

	file_stream_close(
	 output_stream );

	return( result );
}

/* Tests the vslvminfo main function with options
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_vslvminfo_options(
     void )
{
	int result = 0;

	/* Test the options that do not open a volume
	 */
	result = vslvm_test_tools_vslvminfo_run(
	          1,
	          _SYSTEM_STRING( "-h" ),
	          NULL,
	          NULL,
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  vslvm_test_output,
	  "Usage: vslvminfo" ) );

	result = vslvm_test_tools_vslvminfo_run(
	          1,
	          _SYSTEM_STRING( "-V" ),
	          NULL,
	          NULL,
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  vslvm_test_output,
	  "Copyright (C)" ) );

	/* Test error cases
	 */
	result = vslvm_test_tools_vslvminfo_run(
	          1,
	          _SYSTEM_STRING( "-Z" ),
	          NULL,
	          NULL,
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  vslvm_test_output,
	  "Invalid argument" ) );

	result = vslvm_test_tools_vslvminfo_run(
	          0,
	          NULL,
	          NULL,
	          NULL,
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  vslvm_test_output,
	  "Missing source volume." ) );

	result = vslvm_test_tools_vslvminfo_run(
	          1,
	          _SYSTEM_STRING( "vslvm_test_tools_vslvminfo.missing" ),
	          NULL,
	          NULL,
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  vslvm_test_output,
	  "Unable to open: " ) );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the vslvminfo main function with a volume
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_vslvminfo_source(
     void )
{
	int result = 0;

	/* Test regular cases
	 */
	result = vslvm_test_tools_vslvminfo_run(
	          1,
	          _SYSTEM_STRING( "vslvm_test_tools_vslvminfo.tmp" ),
	          NULL,
	          NULL,
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  vslvm_test_output,
	  "Volume Group (VG):" ) );

	result = vslvm_test_tools_vslvminfo_run(
	          2,
	          _SYSTEM_STRING( "-v" ),
	          _SYSTEM_STRING( "vslvm_test_tools_vslvminfo.tmp" ),
	          NULL,
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  vslvm_test_output,
	  "Volume Group (VG):" ) );

	result = vslvm_test_tools_vslvminfo_run(
	          3,
	          _SYSTEM_STRING( "-o" ),
	          _SYSTEM_STRING( "0" ),
	          _SYSTEM_STRING( "vslvm_test_tools_vslvminfo.tmp" ),
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  vslvm_test_output,
	  "Volume Group (VG):" ) );

	/* An unsupported volume offset is ignored
	 */
	result = vslvm_test_tools_vslvminfo_run(
	          3,
	          _SYSTEM_STRING( "-o" ),
	          _SYSTEM_STRING( "invalid" ),
	          _SYSTEM_STRING( "vslvm_test_tools_vslvminfo.tmp" ),
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  vslvm_test_output,
	  "Unsupported volume offset" ) );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  vslvm_test_output,
	  "Volume Group (VG):" ) );

	/* Test error cases where there is no volume at the volume offset
	 */
	result = vslvm_test_tools_vslvminfo_run(
	          3,
	          _SYSTEM_STRING( "-o" ),
	          _SYSTEM_STRING( "4096" ),
	          _SYSTEM_STRING( "vslvm_test_tools_vslvminfo.tmp" ),
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  vslvm_test_output,
	  "Unable to open: " ) );

	return( 1 );

on_error:
	return( 0 );
}

#if defined( HAVE_VSLVM_TEST_RWLOCK )

/* Tests the vslvminfo main function where printing the information fails
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_vslvminfo_print_failure(
     void )
{
	int result = 0;

	vslvm_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = vslvm_test_tools_vslvminfo_run(
	          1,
	          _SYSTEM_STRING( "vslvm_test_tools_vslvminfo.tmp" ),
	          NULL,
	          NULL,
	          NULL );

	vslvm_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  vslvm_test_output,
	  "Unable to print information." ) );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( HAVE_VSLVM_TEST_RWLOCK ) */

#if defined( VSLVM_TEST_FUNCTION_HOOKS )

/* Tests the vslvminfo main function with library functions failing
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_vslvminfo_library_failures(
     void )
{
	int result = 0;

	/* Test where setting the output mode fails
	 */
	vslvm_test_setvbuf_attempts_before_fail = 0;

	result = vslvm_test_tools_vslvminfo_run(
	          1,
	          _SYSTEM_STRING( "vslvm_test_tools_vslvminfo.tmp" ),
	          NULL,
	          NULL,
	          NULL );

	vslvm_test_setvbuf_attempts_before_fail = -1;

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  vslvm_test_output,
	  "Unable to initialize output settings." ) );

	/* Test where closing the volume fails
	 */
	vslvm_test_close_attempts_before_fail = 0;

	result = vslvm_test_tools_vslvminfo_run(
	          1,
	          _SYSTEM_STRING( "vslvm_test_tools_vslvminfo.tmp" ),
	          NULL,
	          NULL,
	          NULL );

	vslvm_test_close_attempts_before_fail = -1;

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  vslvm_test_output,
	  "Unable to close info handle." ) );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the vslvminfo_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_vslvminfo_signal_handler(
     void )
{
	FILE *output_stream      = NULL;
	libcerror_error_t *error = NULL;
	int result               = 0;

	output_stream = tmpfile();

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	result = info_handle_initialize(
	          &vslvminfo_info_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Closing stdin is made to fail, so that stdin remains open
	 */
	vslvm_test_close_attempts_before_fail = 0;

	result = vslvm_test_tools_redirect_output(
	          output_stream );

	vslvminfo_signal_handler(
	 0 );

	vslvm_test_tools_restore_output();

	vslvm_test_close_attempts_before_fail = -1;

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "vslvminfo_abort",
	 vslvminfo_abort,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "abort",
	 vslvminfo_info_handle->abort,
	 1 );

	result = info_handle_free(
	          &vslvminfo_info_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Without an info handle
	 */
	vslvminfo_abort = 0;

	vslvm_test_close_attempts_before_fail = 0;

	result = vslvm_test_tools_redirect_output(
	          output_stream );

	vslvminfo_signal_handler(
	 0 );

	vslvm_test_tools_restore_output();

	vslvm_test_close_attempts_before_fail = -1;

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "vslvminfo_abort",
	 vslvminfo_abort,
	 1 );

	vslvminfo_abort = 0;

	file_stream_close(
	 output_stream );

	return( 1 );

on_error:
	vslvm_test_close_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( vslvminfo_info_handle != NULL )
	{
		info_handle_free(
		 &vslvminfo_info_handle,
		 NULL );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	return( 0 );
}

#endif /* defined( VSLVM_TEST_FUNCTION_HOOKS ) */

#if defined( HAVE_VSLVM_TEST_MEMORY )

/* Tests the vslvminfo main function with malloc failing
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_vslvminfo_memory_failures(
     void )
{
	int result      = 0;
	int test_number = 0;

	/* The first allocations are those of the info handle and of opening the volume
	 */
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		vslvm_test_main_malloc_attempts_before_fail = test_number;

		result = vslvm_test_tools_vslvminfo_run(
		          3,
		          _SYSTEM_STRING( "-o" ),
		          _SYSTEM_STRING( "0" ),
		          _SYSTEM_STRING( "vslvm_test_tools_vslvminfo.tmp" ),
		          NULL );

		vslvm_test_main_malloc_attempts_before_fail = -1;

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			VSLVM_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 EXIT_FAILURE );
		}
	}
	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc VSLVM_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] VSLVM_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc VSLVM_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] VSLVM_TEST_ATTRIBUTE_UNUSED )
#endif
{
	VSLVM_TEST_UNREFERENCED_PARAMETER( argc )
	VSLVM_TEST_UNREFERENCED_PARAMETER( argv )

	if( vslvm_test_tools_create_file(
	     "vslvm_test_tools_vslvminfo.tmp" ) != 1 )
	{
		goto on_error;
	}
	VSLVM_TEST_RUN(
	 "vslvminfo_options",
	 vslvm_test_tools_vslvminfo_options );

	VSLVM_TEST_RUN(
	 "vslvminfo_source",
	 vslvm_test_tools_vslvminfo_source );

#if defined( HAVE_VSLVM_TEST_RWLOCK )

	VSLVM_TEST_RUN(
	 "vslvminfo_print_failure",
	 vslvm_test_tools_vslvminfo_print_failure );

#endif /* defined( HAVE_VSLVM_TEST_RWLOCK ) */

#if defined( VSLVM_TEST_FUNCTION_HOOKS )

	VSLVM_TEST_RUN(
	 "vslvminfo_library_failures",
	 vslvm_test_tools_vslvminfo_library_failures );

	VSLVM_TEST_RUN(
	 "vslvminfo_signal_handler",
	 vslvm_test_tools_vslvminfo_signal_handler );

#endif /* defined( VSLVM_TEST_FUNCTION_HOOKS ) */

#if defined( HAVE_VSLVM_TEST_MEMORY )

	VSLVM_TEST_RUN(
	 "vslvminfo_memory_failures",
	 vslvm_test_tools_vslvminfo_memory_failures );

#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	remove(
	 "vslvm_test_tools_vslvminfo.tmp" );

	return( EXIT_SUCCESS );

on_error:
	remove(
	 "vslvm_test_tools_vslvminfo.tmp" );

	return( EXIT_FAILURE );
}

