/*
 * Tools vslvmmount program test program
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

/* The main function of vslvmmount is built under another name, set by the preprocessor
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
#include "vslvm_test_tools_functions.h"
#include "vslvm_test_unused.h"

#include "../vslvmtools/mount_fuse.h"
#include "../vslvmtools/mount_handle.h"
#include "../vslvmtools/vslvmtools_getopt.h"
#include "../vslvmtools/vslvmtools_signal.h"

/* The stand-ins match the declarations of libfuse3 before version 3.17
 */
#if defined( HAVE_LIBFUSE3 ) && !defined( WINAPI ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ )
#if ( FUSE_MAJOR_VERSION == 3 ) && ( FUSE_MINOR_VERSION < 17 )

#define VSLVM_TEST_VSLVMMOUNT		1

#endif /* ( FUSE_MAJOR_VERSION == 3 ) && ( FUSE_MINOR_VERSION < 17 ) */
#endif /* defined( HAVE_LIBFUSE3 ) && !defined( WINAPI ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ ) */

#if defined( VSLVM_TEST_VSLVMMOUNT )

extern mount_handle_t *vslvmmount_mount_handle;
extern int vslvmmount_abort;

void vslvmmount_signal_handler(
      vslvmtools_signal_t signal );

int vslvm_test_vslvmmount_main(
     int argc,
     char * const argv[] );

/* The functions of the FUSE library that the stand-ins make fail
 */
enum VSLVM_TEST_FUSE_FAILURES
{
	VSLVM_TEST_FUSE_FAILURE_NONE,
	VSLVM_TEST_FUSE_FAILURE_ADD_ARGUMENT_1,
	VSLVM_TEST_FUSE_FAILURE_ADD_ARGUMENT_2,
	VSLVM_TEST_FUSE_FAILURE_ADD_ARGUMENT_3,
	VSLVM_TEST_FUSE_FAILURE_CLEAR_OPERATIONS,
	VSLVM_TEST_FUSE_FAILURE_NEW,
	VSLVM_TEST_FUSE_FAILURE_MOUNT,
	VSLVM_TEST_FUSE_FAILURE_DAEMONIZE,
	VSLVM_TEST_FUSE_FAILURE_LOOP
};

static int vslvm_test_fuse_failure                        = VSLVM_TEST_FUSE_FAILURE_NONE;
static int vslvm_test_fuse_number_of_add_argument_calls   = 0;
static int vslvm_test_fuse_number_of_daemonize_calls      = 0;
static int vslvm_test_fuse_number_of_loop_calls           = 0;
static int vslvm_test_fuse_getattr_result                 = 0;
static int vslvm_test_fuse_handle                         = 0;
static char vslvm_test_fuse_mount_point[ 16 ]             = { 0 };
static char vslvm_test_fuse_extended_options[ 16 ]        = { 0 };
static struct fuse_operations vslvm_test_fuse_operations;

/* Closes the mount handle
 * called by the stand-ins that make the main function fail before it has a FUSE handle
 */
static void vslvm_test_tools_vslvmmount_close_mount_handle(
             void )
{
	mount_handle_close(
	 vslvmmount_mount_handle,
	 NULL );
}

/* Stand-ins for the functions of the FUSE library, which are used instead of those of the library
 */
int fuse_opt_add_arg(
     struct fuse_args *arguments VSLVM_TEST_ATTRIBUTE_UNUSED,
     const char *argument )
{
	VSLVM_TEST_UNREFERENCED_PARAMETER( arguments )

	vslvm_test_fuse_number_of_add_argument_calls++;

	if( vslvm_test_fuse_number_of_add_argument_calls == ( vslvm_test_fuse_failure - VSLVM_TEST_FUSE_FAILURE_ADD_ARGUMENT_1 + 1 ) )
	{
		vslvm_test_tools_vslvmmount_close_mount_handle();

		return( -1 );
	}
	if( vslvm_test_fuse_number_of_add_argument_calls == 3 )
	{
		narrow_string_copy(
		 vslvm_test_fuse_extended_options,
		 argument,
		 narrow_string_length(
		  argument ) + 1 );

#if defined( HAVE_VSLVM_TEST_MEMORY )
		if( vslvm_test_fuse_failure == VSLVM_TEST_FUSE_FAILURE_CLEAR_OPERATIONS )
		{
			vslvm_test_tools_vslvmmount_close_mount_handle();

			/* The next memset clears the FUSE operations
			 */
			vslvm_test_memset_attempts_before_fail = 0;
		}
#endif
	}
	return( 0 );
}

void fuse_opt_free_args(
      struct fuse_args *arguments VSLVM_TEST_ATTRIBUTE_UNUSED )
{
	VSLVM_TEST_UNREFERENCED_PARAMETER( arguments )
}

struct fuse *fuse_new(
              struct fuse_args *arguments VSLVM_TEST_ATTRIBUTE_UNUSED,
              const struct fuse_operations *operations,
              size_t operations_size,
              void *private_data VSLVM_TEST_ATTRIBUTE_UNUSED )
{
	VSLVM_TEST_UNREFERENCED_PARAMETER( arguments )
	VSLVM_TEST_UNREFERENCED_PARAMETER( private_data )

#if defined( HAVE_VSLVM_TEST_MEMORY )
	/* Clearing the FUSE operations did not fail, for example since memset was inlined
	 */
	if( vslvm_test_fuse_failure == VSLVM_TEST_FUSE_FAILURE_CLEAR_OPERATIONS )
	{
		return( NULL );
	}
#endif
	if( ( vslvm_test_fuse_failure == VSLVM_TEST_FUSE_FAILURE_NEW )
	 || ( operations_size != sizeof( struct fuse_operations ) ) )
	{
		vslvm_test_tools_vslvmmount_close_mount_handle();

		return( NULL );
	}
	memory_copy(
	 &vslvm_test_fuse_operations,
	 operations,
	 sizeof( struct fuse_operations ) );

	return( (struct fuse *) &vslvm_test_fuse_handle );
}

int fuse_mount(
     struct fuse *handle VSLVM_TEST_ATTRIBUTE_UNUSED,
     const char *mount_point )
{
	VSLVM_TEST_UNREFERENCED_PARAMETER( handle )

	narrow_string_copy(
	 vslvm_test_fuse_mount_point,
	 mount_point,
	 narrow_string_length(
	  mount_point ) + 1 );

	if( vslvm_test_fuse_failure == VSLVM_TEST_FUSE_FAILURE_MOUNT )
	{
		return( -1 );
	}
	return( 0 );
}

int fuse_daemonize(
     int foreground VSLVM_TEST_ATTRIBUTE_UNUSED )
{
	VSLVM_TEST_UNREFERENCED_PARAMETER( foreground )

	vslvm_test_fuse_number_of_daemonize_calls++;

	if( vslvm_test_fuse_failure == VSLVM_TEST_FUSE_FAILURE_DAEMONIZE )
	{
		return( -1 );
	}
	return( 0 );
}

int fuse_loop(
     struct fuse *handle VSLVM_TEST_ATTRIBUTE_UNUSED )
{
	struct stat stat_info;

	VSLVM_TEST_UNREFERENCED_PARAMETER( handle )

	vslvm_test_fuse_number_of_loop_calls++;

	if( vslvm_test_fuse_failure == VSLVM_TEST_FUSE_FAILURE_LOOP )
	{
		return( -1 );
	}
	/* Use the file system the way FUSE would
	 */
	vslvm_test_fuse_getattr_result = vslvm_test_fuse_operations.getattr(
	                                  "/lvm1",
	                                  &stat_info,
	                                  NULL );

	return( 0 );
}

void fuse_unmount(
      struct fuse *handle VSLVM_TEST_ATTRIBUTE_UNUSED )
{
	VSLVM_TEST_UNREFERENCED_PARAMETER( handle )
}

void fuse_destroy(
      struct fuse *handle VSLVM_TEST_ATTRIBUTE_UNUSED )
{
	VSLVM_TEST_UNREFERENCED_PARAMETER( handle )

	vslvm_test_fuse_operations.destroy(
	 NULL );
}

/* The output of the last run of the main function
 */
static char vslvm_test_output[ 4096 ];

#if defined( HAVE_VSLVM_TEST_MEMORY )

/* The number of allocations the main function can do before malloc fails
 */
static int vslvm_test_main_malloc_attempts_before_fail = -1;

#endif

/* Runs the vslvmmount main function with up to 6 arguments
 * Returns the exit status
 */
static int vslvm_test_tools_vslvmmount_run(
            const char *argument1,
            const char *argument2,
            const char *argument3,
            const char *argument4,
            const char *argument5,
            const char *argument6 )
{
	FILE *output_stream = NULL;
	int result          = -1;
	char *arguments[ 8 ];

	int number_of_arguments = 1;

	arguments[ 0 ] = (char *) "vslvmmount";
	arguments[ 1 ] = (char *) argument1;
	arguments[ 2 ] = (char *) argument2;
	arguments[ 3 ] = (char *) argument3;
	arguments[ 4 ] = (char *) argument4;
	arguments[ 5 ] = (char *) argument5;
	arguments[ 6 ] = (char *) argument6;
	arguments[ 7 ] = NULL;

	while( arguments[ number_of_arguments ] != NULL )
	{
		number_of_arguments++;
	}
	vslvm_test_fuse_number_of_add_argument_calls = 0;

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
		result = vslvm_test_vslvmmount_main(
		          number_of_arguments,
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

/* Tests the vslvmmount main function with options and missing arguments
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_vslvmmount_options(
     void )
{
	int result = 0;

	/* Test the options that do not mount a volume
	 */
	result = vslvm_test_tools_vslvmmount_run(
	          "-h",
	          NULL,
	          NULL,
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
	  "Usage: vslvmmount" ) );

	result = vslvm_test_tools_vslvmmount_run(
	          "-V",
	          NULL,
	          NULL,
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
	result = vslvm_test_tools_vslvmmount_run(
	          "-Z",
	          NULL,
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
	  "Invalid argument" ) );

	result = vslvm_test_tools_vslvmmount_run(
	          NULL,
	          NULL,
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

	result = vslvm_test_tools_vslvmmount_run(
	          "vslvm_test_tools_vslvmmount.tmp",
	          NULL,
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
	  "Missing mount point." ) );

	result = vslvm_test_tools_vslvmmount_run(
	          "vslvm_test_tools_vslvmmount.missing",
	          "mountpoint",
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
	  "Unable to open source volume" ) );

	result = vslvm_test_tools_vslvmmount_run(
	          "-o",
	          "4096",
	          "vslvm_test_tools_vslvmmount.tmp",
	          "mountpoint",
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
	  "Unable to open source volume" ) );

	result = vslvm_test_tools_vslvmmount_run(
	          "-o",
	          "invalid",
	          "vslvm_test_tools_vslvmmount.tmp",
	          "mountpoint",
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
	  "Unable to set volume offset." ) );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the vslvmmount main function mounting a volume
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_vslvmmount_mount(
     void )
{
	int result = 0;

	/* Test mounting in the background
	 */
	vslvm_test_fuse_number_of_daemonize_calls = 0;
	vslvm_test_fuse_number_of_loop_calls      = 0;
	vslvm_test_fuse_getattr_result            = -1;

	result = vslvm_test_tools_vslvmmount_run(
	          "vslvm_test_tools_vslvmmount.tmp",
	          "mountpoint",
	          NULL,
	          NULL,
	          NULL,
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "number_of_daemonize_calls",
	 vslvm_test_fuse_number_of_daemonize_calls,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "number_of_loop_calls",
	 vslvm_test_fuse_number_of_loop_calls,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "getattr_result",
	 vslvm_test_fuse_getattr_result,
	 0 );

	result = narrow_string_compare(
	          vslvm_test_fuse_mount_point,
	          "mountpoint",
	          11 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* The mount handle is freed by the destroy operation
	 */
	VSLVM_TEST_ASSERT_IS_NULL(
	 "vslvmmount_mount_handle",
	 vslvmmount_mount_handle );

	/* Verbose output keeps the process in the foreground
	 */
	vslvm_test_fuse_number_of_daemonize_calls = 0;

	result = vslvm_test_tools_vslvmmount_run(
	          "-v",
	          "-o",
	          "0",
	          "vslvm_test_tools_vslvmmount.tmp",
	          "mountpoint",
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "number_of_daemonize_calls",
	 vslvm_test_fuse_number_of_daemonize_calls,
	 0 );

	/* Test with extended options
	 */
	result = vslvm_test_tools_vslvmmount_run(
	          "-X",
	          "allow_root",
	          "vslvm_test_tools_vslvmmount.tmp",
	          "mountpoint",
	          NULL,
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = narrow_string_compare(
	          vslvm_test_fuse_extended_options,
	          "allow_root",
	          11 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the vslvmmount main function with the FUSE functions failing
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_vslvmmount_fuse_failures(
     void )
{
	/* The expected output per value of VSLVM_TEST_FUSE_FAILURES
	 */
	const char *expected_strings[ 9 ] = {
		NULL,
		"Unable add fuse arguments.",
		"Unable add fuse arguments.",
		"Unable add fuse arguments.",
		NULL,
		"Unable to create fuse handle.",
		"Unable to fuse mount file system.",
		"Unable to daemonize fuse.",
		"Unable to run fuse loop." };

	int failure = 0;
	int result  = 0;

	for( failure = VSLVM_TEST_FUSE_FAILURE_ADD_ARGUMENT_1;
	     failure <= VSLVM_TEST_FUSE_FAILURE_LOOP;
	     failure++ )
	{
		/* This failure needs memset to fail
		 */
		if( failure == VSLVM_TEST_FUSE_FAILURE_CLEAR_OPERATIONS )
		{
			continue;
		}
		vslvm_test_fuse_failure = failure;

		result = vslvm_test_tools_vslvmmount_run(
		          "-X",
		          "allow_root",
		          "vslvm_test_tools_vslvmmount.tmp",
		          "mountpoint",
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
		  expected_strings[ failure ] ) );

		VSLVM_TEST_ASSERT_IS_NULL(
		 "vslvmmount_mount_handle",
		 vslvmmount_mount_handle );
	}
	vslvm_test_fuse_failure = VSLVM_TEST_FUSE_FAILURE_NONE;

	return( 1 );

on_error:
	vslvm_test_fuse_failure = VSLVM_TEST_FUSE_FAILURE_NONE;

	return( 0 );
}

#if defined( HAVE_VSLVM_TEST_MEMORY )

/* Tests the vslvmmount main function with malloc and memset failing
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_vslvmmount_memory_failures(
     void )
{
	int result      = 0;
	int test_number = 0;

	/* The first allocations are those of the mount handle and of opening the volume
	 */
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		vslvm_test_main_malloc_attempts_before_fail = test_number;

		result = vslvm_test_tools_vslvmmount_run(
		          "vslvm_test_tools_vslvmmount.tmp",
		          "mountpoint",
		          NULL,
		          NULL,
		          NULL,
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
	/* Test where clearing the FUSE operations fails
	 */
	vslvm_test_fuse_failure = VSLVM_TEST_FUSE_FAILURE_CLEAR_OPERATIONS;

	result = vslvm_test_tools_vslvmmount_run(
	          "-X",
	          "allow_root",
	          "vslvm_test_tools_vslvmmount.tmp",
	          "mountpoint",
	          NULL,
	          NULL );

	vslvm_test_fuse_failure = VSLVM_TEST_FUSE_FAILURE_NONE;

	if( vslvm_test_memset_attempts_before_fail != -1 )
	{
		vslvm_test_memset_attempts_before_fail = -1;
	}
	else
	{
		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		VSLVM_TEST_ASSERT_IS_NOT_NULL(
		 "output",
		 strstr(
		  vslvm_test_output,
		  "Unable to clear fuse operations." ) );
	}
	return( 1 );

on_error:
	vslvm_test_fuse_failure = VSLVM_TEST_FUSE_FAILURE_NONE;

	return( 0 );
}

#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

#if defined( VSLVM_TEST_FUNCTION_HOOKS )

/* Tests the vslvmmount main function with setting the output mode failing
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_vslvmmount_output_failure(
     void )
{
	int result = 0;

	vslvm_test_setvbuf_attempts_before_fail = 0;

	result = vslvm_test_tools_vslvmmount_run(
	          "-h",
	          NULL,
	          NULL,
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

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the vslvmmount_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_vslvmmount_signal_handler(
     void )
{
	FILE *output_stream      = NULL;
	libcerror_error_t *error = NULL;
	int result               = 0;

	output_stream = tmpfile();

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	result = mount_handle_initialize(
	          &vslvmmount_mount_handle,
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

	vslvmmount_signal_handler(
	 0 );

	vslvm_test_tools_restore_output();

	vslvm_test_close_attempts_before_fail = -1;

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "vslvmmount_abort",
	 vslvmmount_abort,
	 1 );

	result = mount_handle_free(
	          &vslvmmount_mount_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Without a mount handle
	 */
	vslvmmount_abort = 0;

	vslvm_test_close_attempts_before_fail = 0;

	result = vslvm_test_tools_redirect_output(
	          output_stream );

	vslvmmount_signal_handler(
	 0 );

	vslvm_test_tools_restore_output();

	vslvm_test_close_attempts_before_fail = -1;

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "vslvmmount_abort",
	 vslvmmount_abort,
	 1 );

	vslvmmount_abort = 0;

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
	if( vslvmmount_mount_handle != NULL )
	{
		mount_handle_free(
		 &vslvmmount_mount_handle,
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

#endif /* defined( VSLVM_TEST_VSLVMMOUNT ) */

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

#if defined( VSLVM_TEST_VSLVMMOUNT )

	if( vslvm_test_tools_create_file(
	     "vslvm_test_tools_vslvmmount.tmp" ) != 1 )
	{
		goto on_error;
	}
	VSLVM_TEST_RUN(
	 "vslvmmount_options",
	 vslvm_test_tools_vslvmmount_options );

	VSLVM_TEST_RUN(
	 "vslvmmount_mount",
	 vslvm_test_tools_vslvmmount_mount );

	VSLVM_TEST_RUN(
	 "vslvmmount_fuse_failures",
	 vslvm_test_tools_vslvmmount_fuse_failures );

#if defined( HAVE_VSLVM_TEST_MEMORY )

	VSLVM_TEST_RUN(
	 "vslvmmount_memory_failures",
	 vslvm_test_tools_vslvmmount_memory_failures );

#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

#if defined( VSLVM_TEST_FUNCTION_HOOKS )

	VSLVM_TEST_RUN(
	 "vslvmmount_output_failure",
	 vslvm_test_tools_vslvmmount_output_failure );

	VSLVM_TEST_RUN(
	 "vslvmmount_signal_handler",
	 vslvm_test_tools_vslvmmount_signal_handler );

#endif /* defined( VSLVM_TEST_FUNCTION_HOOKS ) */

	remove(
	 "vslvm_test_tools_vslvmmount.tmp" );

#endif /* defined( VSLVM_TEST_VSLVMMOUNT ) */

	return( EXIT_SUCCESS );

#if defined( VSLVM_TEST_VSLVMMOUNT )

on_error:
	remove(
	 "vslvm_test_tools_vslvmmount.tmp" );

	return( EXIT_FAILURE );
#endif
}

