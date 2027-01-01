/*
 * Read/write lock functions for testing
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

#include "vslvm_test_rwlock.h"

#if defined( HAVE_VSLVM_TEST_RWLOCK )

#if !defined( __USE_GNU )
#define __USE_GNU
#define VSLVM_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( VSLVM_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef VSLVM_TEST_DEFINITION_GNU
#endif

#include <errno.h>
#include <pthread.h>

static int (*vslvm_test_real_pthread_rwlock_destroy)( pthread_rwlock_t * ) = NULL;
int vslvm_test_pthread_rwlock_destroy_attempts_before_fail                = -1;

/* Custom pthread_rwlock_destroy for testing error cases
 * Returns 0 on success or an error number on error
 */
int pthread_rwlock_destroy(
     pthread_rwlock_t *rwlock )
{
	if( vslvm_test_real_pthread_rwlock_destroy == NULL )
	{
		vslvm_test_real_pthread_rwlock_destroy = dlsym(
		                                      RTLD_NEXT,
		                                      "pthread_rwlock_destroy" );
	}
	if( vslvm_test_pthread_rwlock_destroy_attempts_before_fail == 0 )
	{
		vslvm_test_pthread_rwlock_destroy_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( vslvm_test_pthread_rwlock_destroy_attempts_before_fail > 0 )
	{
		vslvm_test_pthread_rwlock_destroy_attempts_before_fail--;
	}
	return( vslvm_test_real_pthread_rwlock_destroy(
	         rwlock ) );
}

static int (*vslvm_test_real_pthread_rwlock_rdlock)( pthread_rwlock_t * ) = NULL;
int vslvm_test_pthread_rwlock_rdlock_attempts_before_fail                = -1;

/* Custom pthread_rwlock_rdlock for testing error cases
 * Returns 0 on success or an error number on error
 */
int pthread_rwlock_rdlock(
     pthread_rwlock_t *rwlock )
{
	if( vslvm_test_real_pthread_rwlock_rdlock == NULL )
	{
		vslvm_test_real_pthread_rwlock_rdlock = dlsym(
		                                      RTLD_NEXT,
		                                      "pthread_rwlock_rdlock" );
	}
	if( vslvm_test_pthread_rwlock_rdlock_attempts_before_fail == 0 )
	{
		vslvm_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( vslvm_test_pthread_rwlock_rdlock_attempts_before_fail > 0 )
	{
		vslvm_test_pthread_rwlock_rdlock_attempts_before_fail--;
	}
	return( vslvm_test_real_pthread_rwlock_rdlock(
	         rwlock ) );
}

static int (*vslvm_test_real_pthread_rwlock_unlock)( pthread_rwlock_t * ) = NULL;
int vslvm_test_pthread_rwlock_unlock_attempts_before_fail                = -1;

/* Custom pthread_rwlock_unlock for testing error cases
 * The lock is released before failing, so that it can be used again
 * Returns 0 on success or an error number on error
 */
int pthread_rwlock_unlock(
     pthread_rwlock_t *rwlock )
{
	if( vslvm_test_real_pthread_rwlock_unlock == NULL )
	{
		vslvm_test_real_pthread_rwlock_unlock = dlsym(
		                                      RTLD_NEXT,
		                                      "pthread_rwlock_unlock" );
	}
	if( vslvm_test_pthread_rwlock_unlock_attempts_before_fail == 0 )
	{
		vslvm_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		vslvm_test_real_pthread_rwlock_unlock(
		 rwlock );

		return( EBUSY );
	}
	else if( vslvm_test_pthread_rwlock_unlock_attempts_before_fail > 0 )
	{
		vslvm_test_pthread_rwlock_unlock_attempts_before_fail--;
	}
	return( vslvm_test_real_pthread_rwlock_unlock(
	         rwlock ) );
}

static int (*vslvm_test_real_pthread_rwlock_wrlock)( pthread_rwlock_t * ) = NULL;
int vslvm_test_pthread_rwlock_wrlock_attempts_before_fail                = -1;

/* Custom pthread_rwlock_wrlock for testing error cases
 * Returns 0 on success or an error number on error
 */
int pthread_rwlock_wrlock(
     pthread_rwlock_t *rwlock )
{
	if( vslvm_test_real_pthread_rwlock_wrlock == NULL )
	{
		vslvm_test_real_pthread_rwlock_wrlock = dlsym(
		                                      RTLD_NEXT,
		                                      "pthread_rwlock_wrlock" );
	}
	if( vslvm_test_pthread_rwlock_wrlock_attempts_before_fail == 0 )
	{
		vslvm_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( vslvm_test_pthread_rwlock_wrlock_attempts_before_fail > 0 )
	{
		vslvm_test_pthread_rwlock_wrlock_attempts_before_fail--;
	}
	return( vslvm_test_real_pthread_rwlock_wrlock(
	         rwlock ) );
}

#endif /* defined( HAVE_VSLVM_TEST_RWLOCK ) */

