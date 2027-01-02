/*
 * Function hooks for testing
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
#include <types.h>

#if defined( HAVE_LOCALE_H )
#include <locale.h>
#endif

#if defined( HAVE_SIGNAL_H )
#include <signal.h>
#endif

#if defined( HAVE_STDIO_H )
#include <stdio.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define VSLVM_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>
#include <stdarg.h>

#if defined( VSLVM_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef VSLVM_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#if defined( HAVE_TIME_H )
#include <time.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "vslvm_test_function_hooks.h"

#if defined( VSLVM_TEST_FUNCTION_HOOKS )

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )

static int (*vslvm_test_real_vfprintf)( FILE *, const char *, va_list ) = NULL;
int vslvm_test_fprintf_attempts_before_fail                             = -1;

/* Custom fprintf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the number of characters printed or -1 on error
 */
int fprintf(
     FILE *stream,
     const char *format,
     ... )
{
	va_list argument_list;

	int result = 0;

	if( vslvm_test_real_vfprintf == NULL )
	{
		vslvm_test_real_vfprintf = dlsym(
		                            RTLD_NEXT,
		                            "vfprintf" );

		if( vslvm_test_real_vfprintf == NULL )
		{
			return( -1 );
		}
	}
	if( vslvm_test_fprintf_attempts_before_fail == 0 )
	{
		vslvm_test_fprintf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( vslvm_test_fprintf_attempts_before_fail > 0 )
	{
		vslvm_test_fprintf_attempts_before_fail--;
	}
	va_start(
	 argument_list,
	 format );

	result = vslvm_test_real_vfprintf(
	          stream,
	          format,
	          argument_list );

	va_end(
	 argument_list );

	return( result );
}

static int (*vslvm_test_real_fclose)( FILE * ) = NULL;
int vslvm_test_fclose_attempts_before_fail     = -1;

/* Custom fclose for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or EOF on error
 */
int fclose(
     FILE *stream )
{
	if( vslvm_test_real_fclose == NULL )
	{
		vslvm_test_real_fclose = dlsym(
		                          RTLD_NEXT,
		                          "fclose" );

		if( vslvm_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( vslvm_test_fclose_attempts_before_fail == 0 )
	{
		vslvm_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( vslvm_test_fclose_attempts_before_fail > 0 )
	{
		vslvm_test_fclose_attempts_before_fail--;
	}
	return( vslvm_test_real_fclose(
	         stream ) );
}

#if defined( HAVE_SIGNAL_H )

/* The type of a signal handler function
 */
typedef void (*vslvm_test_sighandler_t)( int );

static vslvm_test_sighandler_t (*vslvm_test_real_signal)( int, vslvm_test_sighandler_t ) = NULL;
int vslvm_test_signal_attempts_before_fail                                               = -1;

/* Custom signal for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the previous handler on success or SIG_ERR on error
 */
vslvm_test_sighandler_t signal(
                         int signum,
                         vslvm_test_sighandler_t handler )
{
	if( vslvm_test_real_signal == NULL )
	{
		vslvm_test_real_signal = dlsym(
		                          RTLD_NEXT,
		                          "signal" );

		if( vslvm_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( vslvm_test_signal_attempts_before_fail == 0 )
	{
		vslvm_test_signal_attempts_before_fail = -1;

		return( SIG_ERR );
	}
	else if( vslvm_test_signal_attempts_before_fail > 0 )
	{
		vslvm_test_signal_attempts_before_fail--;
	}
	return( vslvm_test_real_signal(
	         signum,
	         handler ) );
}

#endif /* defined( HAVE_SIGNAL_H ) */

#if defined( HAVE_CLOCK_GETTIME )

static int (*vslvm_test_real_clock_gettime)( clockid_t, struct timespec * ) = NULL;
int vslvm_test_clock_gettime_attempts_before_fail = -1;

/* Custom clock_gettime for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or -1 on error
 */
int clock_gettime(
     clockid_t clock_identifier,
     struct timespec *time_structure )
{
	if( vslvm_test_real_clock_gettime == NULL )
	{
		vslvm_test_real_clock_gettime = dlsym(
		                                RTLD_NEXT,
		                                "clock_gettime" );

		if( vslvm_test_real_clock_gettime == NULL )
		{
			return( -1 );
		}
	}
	if( vslvm_test_clock_gettime_attempts_before_fail == 0 )
	{
		vslvm_test_clock_gettime_attempts_before_fail = -1;

		return( -1 );
	}
	else if( vslvm_test_clock_gettime_attempts_before_fail > 0 )
	{
		vslvm_test_clock_gettime_attempts_before_fail--;
	}
	return( vslvm_test_real_clock_gettime(
	         clock_identifier,
	         time_structure ) );
}

#endif /* defined( HAVE_CLOCK_GETTIME ) */

#if defined( HAVE_CLOSE ) && !defined( WINAPI )

static int (*vslvm_test_real_close)( int ) = NULL;
int vslvm_test_close_attempts_before_fail  = -1;
int vslvm_test_close_number_of_failures    = 1;

/* Custom close for testing function error cases
 * Once it starts to fail it does so for the remaining vslvm_test_close_number_of_failures
 * calls, without closing the file descriptor
 * Returns 0 if successful or -1 on error
 */
int close(
     int file_descriptor )
{
	if( vslvm_test_real_close == NULL )
	{
		vslvm_test_real_close = dlsym(
		                         RTLD_NEXT,
		                         "close" );

		if( vslvm_test_real_close == NULL )
		{
			return( -1 );
		}
	}
	if( vslvm_test_close_attempts_before_fail == 0 )
	{
		vslvm_test_close_number_of_failures--;

		if( vslvm_test_close_number_of_failures <= 0 )
		{
			vslvm_test_close_attempts_before_fail = -1;
		}
		return( -1 );
	}
	else if( vslvm_test_close_attempts_before_fail > 0 )
	{
		vslvm_test_close_attempts_before_fail--;
	}
	return( vslvm_test_real_close(
	         file_descriptor ) );
}

#endif /* defined( HAVE_CLOSE ) && !defined( WINAPI ) */

#if defined( HAVE_LOCALE_H ) && defined( HAVE_LOCALECONV )

static struct lconv *(*vslvm_test_real_localeconv)( void ) = NULL;
int vslvm_test_localeconv_attempts_before_fail = -1;

/* Custom localeconv for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the locale data on success or NULL on error
 */
struct lconv * localeconv(
     void )
{
	if( vslvm_test_real_localeconv == NULL )
	{
		vslvm_test_real_localeconv = dlsym(
		                             RTLD_NEXT,
		                             "localeconv" );

		if( vslvm_test_real_localeconv == NULL )
		{
			return( NULL );
		}
	}
	if( vslvm_test_localeconv_attempts_before_fail == 0 )
	{
		vslvm_test_localeconv_attempts_before_fail = -1;

		return( NULL );
	}
	else if( vslvm_test_localeconv_attempts_before_fail > 0 )
	{
		vslvm_test_localeconv_attempts_before_fail--;
	}
	return( vslvm_test_real_localeconv() );
}

#endif /* defined( HAVE_LOCALE_H ) && defined( HAVE_LOCALECONV ) */

static int (*vslvm_test_real_setvbuf)( FILE *, char *, int, size_t ) = NULL;
int vslvm_test_setvbuf_attempts_before_fail = -1;

/* Custom setvbuf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or non-zero on error
 */
int setvbuf(
     FILE *stream,
     char *buffer,
     int mode,
     size_t size )
{
	if( vslvm_test_real_setvbuf == NULL )
	{
		vslvm_test_real_setvbuf = dlsym(
		                          RTLD_NEXT,
		                          "setvbuf" );

		if( vslvm_test_real_setvbuf == NULL )
		{
			return( -1 );
		}
	}
	if( vslvm_test_setvbuf_attempts_before_fail == 0 )
	{
		vslvm_test_setvbuf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( vslvm_test_setvbuf_attempts_before_fail > 0 )
	{
		vslvm_test_setvbuf_attempts_before_fail--;
	}
	return( vslvm_test_real_setvbuf(
	         stream,
	         buffer,
	         mode,
	         size ) );
}

static int (*vslvm_test_real_vsnprintf)( char *, size_t, const char *, va_list ) = NULL;
int vslvm_test_snprintf_attempts_before_fail                                     = -1;

/* Custom snprintf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the number of characters printed or -1 on error
 */
int snprintf(
     char *string,
     size_t size,
     const char *format,
     ... )
{
	va_list argument_list;

	int result = 0;

	if( vslvm_test_real_vsnprintf == NULL )
	{
		vslvm_test_real_vsnprintf = dlsym(
		                             RTLD_NEXT,
		                             "vsnprintf" );

		if( vslvm_test_real_vsnprintf == NULL )
		{
			return( -1 );
		}
	}
	if( vslvm_test_snprintf_attempts_before_fail == 0 )
	{
		vslvm_test_snprintf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( vslvm_test_snprintf_attempts_before_fail > 0 )
	{
		vslvm_test_snprintf_attempts_before_fail--;
	}
	va_start(
	 argument_list,
	 format );

	result = vslvm_test_real_vsnprintf(
	          string,
	          size,
	          format,
	          argument_list );

	va_end(
	 argument_list );

	return( result );
}

#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */
#endif /* defined( VSLVM_TEST_FUNCTION_HOOKS ) */
