/*
 * Tools getopt functions test program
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
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_STRING_H ) || defined( WINAPI )
#include <string.h>
#endif

#include "vslvm_test_macros.h"
#include "vslvm_test_unused.h"

#include "../vslvmtools/vslvmtools_getopt.h"

/* The test options used by the tests
 */
static const vslvmtools_option_t vslvm_test_tools_getopt_options[] =
{
	{ 'o', "offset", "The volume offset in bytes" },
	{ 'h', NULL, "Print the usage information" },
	{ 0, "source", "The source volume" },
	{ 'v', NULL, NULL }
};

/* Tests the vslvmtools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	size_t options_string_length = 0;
	int compare_result           = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = vslvmtools_getopt_get_options_string(
	          vslvm_test_tools_getopt_options,
	          4,
	          options_string,
	          16 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	VSLVM_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 3 );

	compare_result = system_string_compare(
	                  options_string,
	                  _SYSTEM_STRING( "o:h" ),
	                  3 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	/* Test without options
	 */
	result = vslvmtools_getopt_get_options_string(
	          vslvm_test_tools_getopt_options,
	          0,
	          options_string,
	          16 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = vslvmtools_getopt_get_options_string(
	          NULL,
	          4,
	          options_string,
	          16 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vslvmtools_getopt_get_options_string(
	          vslvm_test_tools_getopt_options,
	          4,
	          NULL,
	          16 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vslvmtools_getopt_get_options_string(
	          vslvm_test_tools_getopt_options,
	          4,
	          options_string,
	          0 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vslvmtools_getopt_get_options_string(
	          vslvm_test_tools_getopt_options,
	          4,
	          options_string,
	          3 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the vslvmtools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream   = NULL;
	size_t iterator     = 0;
	size_t read_count   = 0;
	int compare_result  = 0;
	int number_of_lines = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	vslvmtools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	vslvmtools_getopt_wrapped_fprint(
	 stdout,
	 0,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	vslvmtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 -1,
	 "",
	 "The quick brown fox",
	 19 );

	vslvmtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	vslvmtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping a text without indentation
	 */
	file_stream = file_stream_open(
	               "vslvm_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vslvmtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	file_stream = file_stream_open(
	               "vslvm_test_tools_getopt.log",
	               FILE_STREAM_OPEN_READ );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	VSLVM_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	compare_result = narrow_string_compare(
	                  buffer,
	                  "The quick brown fox",
	                  19 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	VSLVM_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 20 ]",
	 (uint8_t) buffer[ 20 ],
	 (uint8_t) '\n' );

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "number_of_lines",
	 number_of_lines,
	 3 );

	result = file_stream_close(
	          file_stream );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	/* Test wrapping a text with indentation and a long word
	 */
	file_stream = file_stream_open(
	               "vslvm_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vslvmtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	vslvmtools_getopt_wrapped_fprint(
	 file_stream,
	 10,
	 0,
	 "",
	 "supercalifragilistic",
	 20 );

	result = file_stream_close(
	          file_stream );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	file_stream = file_stream_open(
	               "vslvm_test_tools_getopt.log",
	               FILE_STREAM_OPEN_READ );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	VSLVM_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	VSLVM_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 17 ]",
	 (uint8_t) buffer[ 17 ],
	 (uint8_t) '\t' );

	VSLVM_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 18 ]",
	 (uint8_t) buffer[ 18 ],
	 (uint8_t) ' ' );

	VSLVM_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 21 ]",
	 (uint8_t) buffer[ 21 ],
	 (uint8_t) ' ' );

	VSLVM_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 22 ]",
	 (uint8_t) buffer[ 22 ],
	 (uint8_t) 'f' );

	result = file_stream_close(
	          file_stream );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	remove(
	 "vslvm_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "vslvm_test_tools_getopt.log" );

	return( 0 );
}

/* Tests the vslvmtools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	vslvmtools_getopt_usage_fprint(
	 NULL,
	 "vslvmtest",
	 "Test description",
	 vslvm_test_tools_getopt_options,
	 4 );

	vslvmtools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 vslvm_test_tools_getopt_options,
	 4 );

	vslvmtools_getopt_usage_fprint(
	 stdout,
	 "vslvmtest",
	 "Test description",
	 NULL,
	 4 );

	/* Test printing the usage information
	 */
	file_stream = file_stream_open(
	               "vslvm_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vslvmtools_getopt_usage_fprint(
	 file_stream,
	 "vslvmtest",
	 "Test description",
	 vslvm_test_tools_getopt_options,
	 4 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "vslvm_test_tools_getopt.log",
	               FILE_STREAM_OPEN_READ );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	VSLVM_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "Usage:",
	                 6 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "offset",
	                 6 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "source",
	                 6 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "vslvm_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "vslvm_test_tools_getopt.log" );

	return( 0 );
}

/* Tests the vslvmtools_getopt_usage_fprint function with a usage string that exceeds the line length
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_getopt_usage_fprint_long_lines(
     void )
{
	/* Options with an argument, options without an argument and positional arguments
	 * that do not fit on a single line of 80 characters
	 */
	vslvmtools_option_t options[ 9 ] = {
		{ 'a', "first_argument_with_a_long_name_of_50_characters__", "first" },
		{ 'b', "second_argument_with_a_long_name_of_50_characters_", "second" },
		{ 'c', NULL, "third" },
		{ 'd', NULL, "fourth" },
		{ 'e', NULL, "fifth" },
		{ 'f', NULL, "sixth" },
		{ 'g', NULL, "seventh" },
		{ 0, "a_positional_argument_with_a_name_of_more_than_80_characters_0123456789_0123456789_0123456789", "source" },
		{ 0, "target", "target" } };

	char buffer[ 2048 ];

	FILE *stream      = NULL;
	size_t read_count = 0;

	stream = tmpfile();

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	vslvmtools_getopt_usage_fprint(
	 stream,
	 "vslvmtest",
	 "Test description",
	 options,
	 9 );

	rewind(
	 stream );

	read_count = file_stream_read(
	              stream,
	              buffer,
	              2047 );

	buffer[ read_count ] = 0;

	file_stream_close(
	 stream );

	stream = NULL;

	/* The second option with an argument is printed on a new line
	 */
	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "buffer",
	 strstr(
	  buffer,
	  "__ ]\n                 [ -b second_argument" ) );

	/* The options without an argument are printed on a new line
	 */
	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "buffer",
	 strstr(
	  buffer,
	  "_ ]\n                 [ -cdefg ]" ) );

	/* The positional argument that follows a line that is too long is printed on a new line
	 */
	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "buffer",
	 strstr(
	  buffer,
	  "6789\n                 target" ) );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		file_stream_close(
		 stream );
	}
	return( 0 );
}

/* Tests the vslvmtools_getopt_get_options_string function with a string that has no room for an argument indicator
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_getopt_get_options_string_too_small(
     void )
{
	vslvmtools_option_t options[ 1 ] = {
		{ 'a', "argument", "help" } };

	system_character_t options_string[ 2 ];

	int result = 0;

	options_string[ 1 ] = (system_character_t) 'z';

	result = vslvmtools_getopt_get_options_string(
	          options,
	          1,
	          options_string,
	          1 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Nothing is written beyond the size of the string
	 */
	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "options_string[ 1 ]",
	 (int) options_string[ 1 ],
	 (int) 'z' );

	return( 1 );

on_error:
	return( 0 );
}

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

	VSLVM_TEST_RUN(
	 "vslvmtools_getopt_get_options_string",
	 vslvm_test_tools_getopt_get_options_string );

	VSLVM_TEST_RUN(
	 "vslvmtools_getopt_wrapped_fprint",
	 vslvm_test_tools_getopt_wrapped_fprint );

	VSLVM_TEST_RUN(
	 "vslvmtools_getopt_usage_fprint",
	 vslvm_test_tools_getopt_usage_fprint );

	VSLVM_TEST_RUN(
	 "vslvmtools_getopt_usage_fprint_long_lines",
	 vslvm_test_tools_getopt_usage_fprint_long_lines );

	VSLVM_TEST_RUN(
	 "vslvmtools_getopt_get_options_string_too_small",
	 vslvm_test_tools_getopt_get_options_string_too_small );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
