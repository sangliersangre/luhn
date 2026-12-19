/*  attribute.h  */

#ifndef ATTRIBUTE_H
#define ATTRIBUTE_H 1

#undef ATTRIBUTE_UNSEQUENCED //ifndef ATTRIBUTE_UNSEQUENCED
#if __clang__ == 1 // &&  __clang_major__ <= 14                //?__apple_build_version__
#  define ATTRIBUTE_UNSEQUENCED /* empty */
#else
#  define ATTRIBUTE_UNSEQUENCED __attribute__ ((__unsequenced__)) //[[__unsequenced__]]
#endif

#if defined(__GCC__) || defined(__clang__)
#  define ATTRIBUTE_ALWAYS_INLINE __attribute__ ((__always_inline__))
#else
#  define ATTRIBUTE_ALWAYS_INLINE /* empty */
#endif

//#if !defined(__STDC_VERSION__) || (__STDC_VERSION__ < 199901L)
    //
//#endif


#ifndef __attribute__
#  if __GNUC__ < 2 || (__GNUC__ == 2 && __GNUC_MINOR__ < 8)
#    define __attribute__(x) /* empty */
#  endif
#endif

#ifndef ATTRIBUTE_NORETURN
#  define ATTRIBUTE_NORETURN __attribute__ ((__noreturn__))
#endif

/* The warn_unused_result attribute appeared first in gcc-3.4.0 */
#undef ATTRIBUTE_WARN_UNUSED_RESULT
#if __GNUC__ < 3 || (__GNUC__ == 3 && __GNUC_MINOR__ < 4)
#  define ATTRIBUTE_WARN_UNUSED_RESULT /* empty */
#else
#  define ATTRIBUTE_WARN_UNUSED_RESULT __attribute__ ((__warn_unused_result__))
#endif

#endif /*  ATTRIBUTE_H  */
// end attribute.h
/* vi: set et ts=4 sw=4: */
