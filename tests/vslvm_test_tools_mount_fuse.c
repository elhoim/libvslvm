/*
 * Tools mount_fuse functions test program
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

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_FCNTL_H ) || defined( WINAPI )
#include <fcntl.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vslvm_test_libcerror.h"
#include "vslvm_test_libvslvm.h"
#include "vslvm_test_macros.h"
#include "vslvm_test_memory.h"
#include "vslvm_test_rwlock.h"
#include "vslvm_test_tools_functions.h"
#include "vslvm_test_unused.h"

#include "../vslvmtools/mount_file_entry.h"
#include "../vslvmtools/mount_fuse.h"
#include "../vslvmtools/mount_handle.h"

mount_handle_t *vslvmmount_mount_handle = NULL;

#if defined( __GNUC__ ) && !defined( LIBVSLVM_DLL_IMPORT ) && !defined( WINAPI ) && ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) )

#define VSLVM_TEST_MOUNT_FUSE		1

#endif

#if defined( VSLVM_TEST_MOUNT_FUSE )

/* The directory entries passed to the filler function
 */
typedef struct vslvm_test_directory vslvm_test_directory_t;

struct vslvm_test_directory
{
	/* The names
	 */
	char names[ 4 ][ 16 ];

	/* The stat information
	 */
	mount_fuse_stat_t stat_info[ 4 ];

	/* The number of entries
	 */
	int number_of_entries;

	/* The number of entries that fit in the directory
	 */
	int maximum_number_of_entries;
};

/* Directory filler function
 * Returns 0 if successful or 1 if the directory is full
 */
#if defined( HAVE_LIBFUSE3 )
static int vslvm_test_tools_mount_fuse_filler(
            void *buffer,
            const char *name,
            const mount_fuse_stat_t *stat_info,
            off_t offset VSLVM_TEST_ATTRIBUTE_UNUSED,
            enum fuse_fill_dir_flags flags VSLVM_TEST_ATTRIBUTE_UNUSED )
#else
static int vslvm_test_tools_mount_fuse_filler(
            void *buffer,
            const char *name,
            const mount_fuse_stat_t *stat_info,
            off_t offset VSLVM_TEST_ATTRIBUTE_UNUSED )
#endif
{
	vslvm_test_directory_t *directory = (vslvm_test_directory_t *) buffer;
	size_t name_length                = 0;

	VSLVM_TEST_UNREFERENCED_PARAMETER( offset )
#if defined( HAVE_LIBFUSE3 )
	VSLVM_TEST_UNREFERENCED_PARAMETER( flags )
#endif

	if( directory->number_of_entries >= directory->maximum_number_of_entries )
	{
		return( 1 );
	}
	name_length = narrow_string_length(
	               name );

	if( name_length > 15 )
	{
		name_length = 15;
	}
	memory_copy(
	 directory->names[ directory->number_of_entries ],
	 name,
	 name_length );

	directory->names[ directory->number_of_entries ][ name_length ] = 0;

	memory_copy(
	 &( directory->stat_info[ directory->number_of_entries ] ),
	 stat_info,
	 sizeof( mount_fuse_stat_t ) );

	directory->number_of_entries++;

	return( 0 );
}

/* Tests the mount_fuse_set_stat_info function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_mount_fuse_set_stat_info(
     void )
{
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	memory_set(
	 &stat_info,
	 0,
	 sizeof( mount_fuse_stat_t ) );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          1234,
	          0x81a4,
	          (int64_t) 1000000001,
	          (int64_t) 2000000002,
	          (int64_t) 3000000003,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if !defined( __APPLE__ )
	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "st_size",
	 (int) stat_info.st_size,
	 1234 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "st_mode",
	 (int) stat_info.st_mode,
	 0x81a4 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "st_nlink",
	 (int) stat_info.st_nlink,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "st_atime",
	 (int) stat_info.st_atime,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "st_ctime",
	 (int) stat_info.st_ctime,
	 2 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "st_mtime",
	 (int) stat_info.st_mtime,
	 3 );
#endif

	/* A directory has 2 links
	 */
	result = mount_fuse_set_stat_info(
	          &stat_info,
	          0,
	          0x41ed,
	          0,
	          0,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if !defined( __APPLE__ )
	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "st_nlink",
	 (int) stat_info.st_nlink,
	 2 );
#endif

	/* Test error cases
	 */
	result = mount_fuse_set_stat_info(
	          NULL,
	          0,
	          0,
	          0,
	          0,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          (size64_t) UINT64_MAX,
	          0,
	          0,
	          0,
	          0,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_fuse_filldir function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_mount_fuse_filldir(
     void )
{
	mount_fuse_stat_t stat_info;
	vslvm_test_directory_t directory;

	libcerror_error_t *error = NULL;
	int result               = 0;

	memory_set(
	 &directory,
	 0,
	 sizeof( vslvm_test_directory_t ) );

	directory.maximum_number_of_entries = 1;

	/* Test regular case without a file entry
	 */
	result = mount_fuse_filldir(
	          &directory,
	          &vslvm_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 directory.number_of_entries,
	 1 );

	result = narrow_string_compare(
	          directory.names[ 0 ],
	          "name",
	          5 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases where the directory is full
	 */
	result = mount_fuse_filldir(
	          &directory,
	          &vslvm_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_fuse_filldir(
	          &directory,
	          NULL,
	          "name",
	          &stat_info,
	          NULL,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSLVM_TEST_MEMORY )

	/* Test mount_fuse_filldir with memset failing
	 */
	vslvm_test_memset_attempts_before_fail = 0;

	result = mount_fuse_filldir(
	          &directory,
	          &vslvm_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
	          NULL,
	          &error );

	if( vslvm_test_memset_attempts_before_fail != -1 )
	{
		vslvm_test_memset_attempts_before_fail = -1;
	}
	else
	{
		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSLVM_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );
	}
	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_fuse_open, mount_fuse_read and mount_fuse_release functions
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_mount_fuse_open_read_release(
     void )
{
	struct fuse_file_info file_info;
	char buffer[ 16 ];

	size_t buffer_index = 0;
	int result          = 0;

	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	file_info.flags = O_RDONLY;

	/* Test mount_fuse_open error cases
	 */
	result = mount_fuse_open(
	          NULL,
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/lvm1",
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/bogus",
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	file_info.flags = O_WRONLY;

	result = mount_fuse_open(
	          "/lvm1",
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EACCES );

	file_info.flags = O_RDONLY;

	/* Test regular cases
	 */
	result = mount_fuse_open(
	          "/lvm1",
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSLVM_TEST_ASSERT_NOT_EQUAL_INT(
	 "file_info.fh",
	 (int) ( file_info.fh != 0 ),
	 0 );

	/* The file handle is already set
	 */
	result = mount_fuse_open(
	          "/lvm1",
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* The logical volume data starts at offset 8192 of the image
	 */
	result = mount_fuse_read(
	          "/lvm1",
	          buffer,
	          16,
	          100,
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 16 );

	for( buffer_index = 0;
	     buffer_index < 16;
	     buffer_index++ )
	{
		VSLVM_TEST_ASSERT_EQUAL_UINT8(
		 "buffer[ buffer_index ]",
		 (uint8_t) buffer[ buffer_index ],
		 (uint8_t) ( ( 8192 + 100 + buffer_index ) % 251 ) );
	}
	result = mount_fuse_read(
	          "/lvm1",
	          buffer,
	          16,
	          VSLVM_TEST_TOOLS_IMAGE_LOGICAL_VOLUME_SIZE - 4,
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 4 );

	/* Test mount_fuse_read error cases
	 */
	result = mount_fuse_read(
	          NULL,
	          buffer,
	          16,
	          0,
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/lvm1",
	          buffer,
	          (size_t) INT_MAX + 1,
	          0,
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/lvm1",
	          buffer,
	          16,
	          0,
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/lvm1",
	          buffer,
	          16,
	          -1,
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* Test mount_fuse_release
	 */
	result = mount_fuse_release(
	          NULL,
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/lvm1",
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/lvm1",
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "file_info.fh",
	 (int) ( file_info.fh != 0 ),
	 0 );

	result = mount_fuse_release(
	          "/lvm1",
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_read(
	          "/lvm1",
	          buffer,
	          16,
	          0,
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	return( 1 );

on_error:
	if( file_info.fh != 0 )
	{
		mount_fuse_release(
		 "/lvm1",
		 &file_info );
	}
	return( 0 );
}

/* Reads the directory
 * Returns the result of mount_fuse_readdir
 */
static int vslvm_test_tools_mount_fuse_read_directory(
            const char *path,
            vslvm_test_directory_t *directory_entries,
            struct fuse_file_info *file_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_readdir(
	         path,
	         directory_entries,
	         &vslvm_test_tools_mount_fuse_filler,
	         0,
	         file_info,
	         0 ) );
#else
	return( mount_fuse_readdir(
	         path,
	         directory_entries,
	         &vslvm_test_tools_mount_fuse_filler,
	         0,
	         file_info ) );
#endif
}

/* Tests the mount_fuse_opendir, mount_fuse_readdir and mount_fuse_releasedir functions
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_mount_fuse_directory(
     void )
{
	struct fuse_file_info file_info;
	vslvm_test_directory_t directory;

	int maximum_number_of_entries = 0;
	int result                    = 0;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	int test_number               = 0;
#endif

	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	memory_set(
	 &directory,
	 0,
	 sizeof( vslvm_test_directory_t ) );

	directory.maximum_number_of_entries = 4;

	/* Test mount_fuse_opendir
	 */
	result = mount_fuse_opendir(
	          NULL,
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/bogus",
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_readdir regular case
	 */
	result = vslvm_test_tools_mount_fuse_read_directory(
	          "/",
	          &directory,
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 directory.number_of_entries,
	 3 );

	result = narrow_string_compare(
	          directory.names[ 0 ],
	          ".",
	          2 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          directory.names[ 1 ],
	          "..",
	          3 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          directory.names[ 2 ],
	          "lvm1",
	          5 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if !defined( __APPLE__ )
	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "st_size",
	 (int) directory.stat_info[ 2 ].st_size,
	 VSLVM_TEST_TOOLS_IMAGE_LOGICAL_VOLUME_SIZE );
#endif

	/* Test mount_fuse_readdir with a directory that is full
	 */
	for( maximum_number_of_entries = 0;
	     maximum_number_of_entries < 3;
	     maximum_number_of_entries++ )
	{
		directory.number_of_entries         = 0;
		directory.maximum_number_of_entries = maximum_number_of_entries;

		result = vslvm_test_tools_mount_fuse_read_directory(
		          "/",
		          &directory,
		          &file_info );

		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
	directory.number_of_entries         = 0;
	directory.maximum_number_of_entries = 4;

	/* Test mount_fuse_readdir error cases
	 */
	result = vslvm_test_tools_mount_fuse_read_directory(
	          NULL,
	          &directory,
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = vslvm_test_tools_mount_fuse_read_directory(
	          "/",
	          &directory,
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

#if defined( HAVE_VSLVM_TEST_MEMORY )

	/* Test mount_fuse_readdir with every malloc failing
	 */
	for( test_number = 0;
	     test_number < 32;
	     test_number++ )
	{
		directory.number_of_entries = 0;

		errno = ENOMEM;

		vslvm_test_malloc_attempts_before_fail = test_number;

		result = vslvm_test_tools_mount_fuse_read_directory(
		          "/",
		          &directory,
		          &file_info );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			break;
		}
		VSLVM_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
	VSLVM_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 32 );

#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	/* Test mount_fuse_releasedir
	 */
	result = mount_fuse_releasedir(
	          NULL,
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "file_info.fh",
	 (int) ( file_info.fh != 0 ),
	 0 );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vslvm_test_tools_mount_fuse_read_directory(
	          "/",
	          &directory,
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	return( 1 );

on_error:
	if( file_info.fh != 0 )
	{
		mount_fuse_releasedir(
		 "/",
		 &file_info );
	}
	return( 0 );
}

/* Tests the mount_fuse_readdir function on a logical volume, which has a parent and no sub file entries
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_mount_fuse_read_logical_volume_directory(
     void )
{
	struct fuse_file_info file_info;
	vslvm_test_directory_t directory;

	int result      = 0;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	int test_number = 0;
#endif

	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	memory_set(
	 &directory,
	 0,
	 sizeof( vslvm_test_directory_t ) );

	directory.maximum_number_of_entries = 4;

	result = mount_fuse_opendir(
	          "/lvm1",
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vslvm_test_tools_mount_fuse_read_directory(
	          "/lvm1",
	          &directory,
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 directory.number_of_entries,
	 2 );

	/* The parent entry does not fit in the directory
	 */
	directory.number_of_entries         = 0;
	directory.maximum_number_of_entries = 1;

	result = vslvm_test_tools_mount_fuse_read_directory(
	          "/lvm1",
	          &directory,
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

#if defined( HAVE_VSLVM_TEST_MEMORY )

	/* Test mount_fuse_readdir with every malloc failing
	 */
	directory.maximum_number_of_entries = 4;

	for( test_number = 0;
	     test_number < 32;
	     test_number++ )
	{
		directory.number_of_entries = 0;

		errno = ENOMEM;

		vslvm_test_malloc_attempts_before_fail = test_number;

		result = vslvm_test_tools_mount_fuse_read_directory(
		          "/lvm1",
		          &directory,
		          &file_info );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			break;
		}
		VSLVM_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
	VSLVM_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 32 );

#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	result = mount_fuse_releasedir(
	          "/lvm1",
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_info.fh != 0 )
	{
		mount_fuse_releasedir(
		 "/lvm1",
		 &file_info );
	}
	return( 0 );
}

/* Retrieves the attributes
 * Returns the result of mount_fuse_getattr
 */
static int vslvm_test_tools_mount_fuse_get_attributes(
            const char *path,
            mount_fuse_stat_t *stat_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_getattr(
	         path,
	         stat_info,
	         NULL ) );
#else
	return( mount_fuse_getattr(
	         path,
	         stat_info ) );
#endif
}

/* Tests the mount_fuse_getattr function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_mount_fuse_getattr(
     void )
{
	mount_fuse_stat_t stat_info;

	int result      = 0;

#if defined( HAVE_VSLVM_TEST_MEMORY )
	int test_number = 0;
#endif

	/* Test regular cases
	 */
	result = vslvm_test_tools_mount_fuse_get_attributes(
	          "/",
	          &stat_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if !defined( __APPLE__ )
	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "st_mode",
	 (int) ( stat_info.st_mode & 0xf000 ),
	 0x4000 );
#endif

	result = vslvm_test_tools_mount_fuse_get_attributes(
	          "/lvm1",
	          &stat_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if !defined( __APPLE__ )
	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "st_mode",
	 (int) ( stat_info.st_mode & 0xf000 ),
	 0x8000 );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "st_size",
	 (int) stat_info.st_size,
	 VSLVM_TEST_TOOLS_IMAGE_LOGICAL_VOLUME_SIZE );
#endif

	/* Test error cases
	 */
	result = vslvm_test_tools_mount_fuse_get_attributes(
	          "/bogus",
	          &stat_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = vslvm_test_tools_mount_fuse_get_attributes(
	          NULL,
	          &stat_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = vslvm_test_tools_mount_fuse_get_attributes(
	          "/",
	          NULL );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

#if defined( HAVE_VSLVM_TEST_MEMORY )

	/* Test mount_fuse_getattr with every malloc failing
	 */
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		vslvm_test_malloc_attempts_before_fail = test_number;

		result = vslvm_test_tools_mount_fuse_get_attributes(
		          "/lvm1",
		          &stat_info );

		if( vslvm_test_malloc_attempts_before_fail != -1 )
		{
			vslvm_test_malloc_attempts_before_fail = -1;

			break;
		}
		VSLVM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -ENOENT );
	}
	VSLVM_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 16 );

	/* Test mount_fuse_getattr with memset failing
	 */
	errno = ENOMEM;

	vslvm_test_memset_attempts_before_fail = 0;

	result = vslvm_test_tools_mount_fuse_get_attributes(
	          "/lvm1",
	          &stat_info );

	if( vslvm_test_memset_attempts_before_fail != -1 )
	{
		vslvm_test_memset_attempts_before_fail = -1;
	}
	else
	{
		VSLVM_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
#endif /* defined( HAVE_VSLVM_TEST_MEMORY ) */

	return( 1 );

on_error:
	return( 0 );
}

#if defined( HAVE_VSLVM_TEST_RWLOCK )

/* Tests the functions that retrieve the size of the logical volume with the read/write lock failing
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_mount_fuse_read_write_lock_failures(
     void )
{
	struct fuse_file_info file_info;
	mount_fuse_stat_t stat_info;
	vslvm_test_directory_t directory;

	int result = 0;

	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	memory_set(
	 &directory,
	 0,
	 sizeof( vslvm_test_directory_t ) );

	directory.maximum_number_of_entries = 4;

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	vslvm_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = vslvm_test_tools_mount_fuse_get_attributes(
	          "/lvm1",
	          &stat_info );

	vslvm_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* The size is retrieved for the "lvm1" entry, which is the third one
	 */
	vslvm_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = vslvm_test_tools_mount_fuse_read_directory(
	          "/",
	          &directory,
	          &file_info );

	vslvm_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 directory.number_of_entries,
	 2 );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	vslvm_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

	if( file_info.fh != 0 )
	{
		mount_fuse_releasedir(
		 "/",
		 &file_info );
	}
	return( 0 );
}

#endif /* defined( HAVE_VSLVM_TEST_RWLOCK ) */

/* Tests the mount_fuse_destroy function
 * Returns 1 if successful or 0 if not
 */
int vslvm_test_tools_mount_fuse_destroy(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular case
	 */
	mount_fuse_destroy(
	 NULL );

	VSLVM_TEST_ASSERT_IS_NULL(
	 "vslvmmount_mount_handle",
	 vslvmmount_mount_handle );

	/* Without a mount handle
	 */
	mount_fuse_destroy(
	 NULL );

	/* A mount handle that was not opened cannot be closed and is not freed
	 */
	result = mount_handle_initialize(
	          &vslvmmount_mount_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	mount_fuse_destroy(
	 NULL );

	VSLVM_TEST_ASSERT_IS_NOT_NULL(
	 "vslvmmount_mount_handle",
	 vslvmmount_mount_handle );

	result = mount_handle_free(
	          &vslvmmount_mount_handle,
	          &error );

	VSLVM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( VSLVM_TEST_MOUNT_FUSE ) */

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
#if defined( VSLVM_TEST_MOUNT_FUSE )
	const char *test_filename = "vslvm_test_tools_mount_fuse.tmp";
	libcerror_error_t *error  = NULL;
#endif

	VSLVM_TEST_UNREFERENCED_PARAMETER( argc )
	VSLVM_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( VSLVM_TEST_MOUNT_FUSE )

	VSLVM_TEST_RUN(
	 "mount_fuse_set_stat_info",
	 vslvm_test_tools_mount_fuse_set_stat_info );

	VSLVM_TEST_RUN(
	 "mount_fuse_filldir",
	 vslvm_test_tools_mount_fuse_filldir );

	/* Initialize test
	 */
	if( ( vslvm_test_tools_create_file(
	       test_filename ) != 1 )
	 || ( mount_handle_initialize(
	       &vslvmmount_mount_handle,
	       &error ) != 1 )
	 || ( mount_handle_set_path_prefix(
	       vslvmmount_mount_handle,
	       _SYSTEM_STRING( "/lvm" ),
	       5,
	       &error ) != 1 )
	 || ( mount_handle_open(
	       vslvmmount_mount_handle,
	       _SYSTEM_STRING( "vslvm_test_tools_mount_fuse.tmp" ),
	       &error ) != 1 ) )
	{
		goto on_error;
	}
	VSLVM_TEST_RUN(
	 "mount_fuse_open_read_release",
	 vslvm_test_tools_mount_fuse_open_read_release );

	VSLVM_TEST_RUN(
	 "mount_fuse_directory",
	 vslvm_test_tools_mount_fuse_directory );

	VSLVM_TEST_RUN(
	 "mount_fuse_read_logical_volume_directory",
	 vslvm_test_tools_mount_fuse_read_logical_volume_directory );

	VSLVM_TEST_RUN(
	 "mount_fuse_getattr",
	 vslvm_test_tools_mount_fuse_getattr );

#if defined( HAVE_VSLVM_TEST_RWLOCK )

	VSLVM_TEST_RUN(
	 "mount_fuse_read_write_lock_failures",
	 vslvm_test_tools_mount_fuse_read_write_lock_failures );

#endif /* defined( HAVE_VSLVM_TEST_RWLOCK ) */

	/* mount_fuse_destroy closes and frees the mount handle
	 */
	VSLVM_TEST_RUN(
	 "mount_fuse_destroy",
	 vslvm_test_tools_mount_fuse_destroy );

	remove(
	 test_filename );

#endif /* defined( VSLVM_TEST_MOUNT_FUSE ) */

	return( EXIT_SUCCESS );

#if defined( VSLVM_TEST_MOUNT_FUSE )

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( vslvmmount_mount_handle != NULL )
	{
		if( vslvmmount_mount_handle->handle != NULL )
		{
			mount_handle_close(
			 vslvmmount_mount_handle,
			 NULL );
		}
		mount_handle_free(
		 &vslvmmount_mount_handle,
		 NULL );
	}
	remove(
	 test_filename );

	return( EXIT_FAILURE );
#endif
}

