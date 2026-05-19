#include "s21_string.h"

#include <errno.h>
#include <limits.h>
#include <stdarg.h>
#include <stdlib.h>
#include <wchar.h>

#define size_t s21_size

typedef unsigned char uchar;

#if defined(__APPLE__)
#define OS_MAC
#define ERR_0 "Undefined error: 0"
#define ERR_19 "Operation not supported by device"
#elif defined(__linux__)
#define OS_LINUX
#define ERR_0 "Success"
#define ERR_19 "No such device"
#else
#error "Unsupported OS"
#endif

#ifdef __APPLE__
static const char *list_errors[] = {
    "Undefined error: 0",
    "Operation not permitted",
    "No such file or directory",
    "No such process",
    "Interrupted system call",
    "Input/output error",
    "Device not configured",
    "Argument list too long",
    "Exec format error",
    "Bad file descriptor",
    "No child processes",
    "Resource deadlock avoided",
    "Cannot allocate memory",
    "Permission denied",
    "Bad address",
    "Block device required",
    "Resource busy",
    "File exists",
    "Cross-device link",
    "Operation not supported by device",
    "Not a directory",
    "Is a directory",
    "Invalid argument",
    "Too many open files in system",
    "Too many open files",
    "Inappropriate ioctl for device",
    "Text file busy",
    "File too large",
    "No space left on device",
    "Illegal seek",
    "Read-only file system",
    "Too many links",
    "Broken pipe",
    "Numerical argument out of domain",
    "Result too large",
    "Resource temporarily unavailable",
    "Operation now in progress",
    "Operation already in progress",
    "Socket operation on non-socket",
    "Destination address required",
    "Message too long",
    "Protocol wrong type for socket",
    "Protocol not available",
    "Protocol not supported",
    "Socket type not supported",
    "Operation not supported",
    "Protocol family not supported",
    "Address family not supported by protocol family",
    "Address already in use",
    "Can't assign requested address",
    "Network is down",
    "Network is unreachable",
    "Network dropped connection on reset",
    "Software caused connection abort",
    "Connection reset by peer",
    "No buffer space available",
    "Socket is already connected",
    "Socket is not connected",
    "Can't send after socket shutdown",
    "Too many references: can't splice",
    "Operation timed out",
    "Connection refused",
    "Too many levels of symbolic links",
    "File name too long",
    "Host is down",
    "No route to host",
    "Directory not empty",
    "Too many processes",
    "Too many users",
    "Disc quota exceeded",
    "Stale NFS file handle",
    "Too many levels of remote in path",
    "RPC struct is bad",
    "RPC version wrong",
    "RPC prog. not avail",
    "Program version wrong",
    "Bad procedure for program",
    "No locks available",
    "Function not implemented",
    "Inappropriate file type or format",
    "Authentication error",
    "Need authenticator",
    "Device power is off",
    "Device error",
    "Value too large to be stored in data type",
    "Bad executable (or shared library)",
    "Bad CPU type in executable",
    "Shared library version mismatch",
    "Malformed Mach-o file",
    "Operation canceled",
    "Identifier removed",
    "No message of desired type",
    "Illegal byte sequence",
    "Attribute not found",
    "Bad message",
    "EMULTIHOP (Reserved)",
    "No message available on STREAM",
    "ENOLINK (Reserved)",
    "No STREAM resources",
    "Not a STREAM",
    "Protocol error",
    "STREAM ioctl timeout",
    "Operation not supported on socket",
    "Policy not found",
    "State not recoverable",
    "Previous owner died",
    "Interface output queue is full",
    "Capabilities insufficient",
};
#define ERR_COUNT 108
#else
#define ERR_COUNT 35
static const char *list_errors[] = {
    ERR_0,                               // 0
    "Operation not permitted",           // 1  EPERM
    "No such file or directory",         // 2  ENOENT
    "No such process",                   // 3  ESRCH
    "Interrupted system call",           // 4  EINTR
    "Input/output error",                // 5  EIO
    "No such device or address",         // 6  ENXIO
    "Argument list too long",            // 7  E2BIG
    "Exec format error",                 // 8  ENOEXEC
    "Bad file descriptor",               // 9  EBADF
    "No child processes",                // 10 ECHILD
    "Resource temporarily unavailable",  // 11 EAGAIN
    "Out of memory",                     // 12 ENOMEM
    "Permission denied",                 // 13 EACCES
    "Bad address",                       // 14 EFAULT
    "Block device required",             // 15 ENOTBLK
    "Device or resource busy",           // 16 EBUSY
    "File exists",                       // 17 EEXIST
    "Invalid cross-device link",         // 18 EXDEV
    ERR_19,                              // 19 ENODEV
    "Not a directory",                   // 20 ENOTDIR
    "Is a directory",                    // 21 EISDIR
    "Invalid argument",                  // 22 EINVAL
    "Too many open files in system",     // 23 ENFILE
    "Too many open files",               // 24 EMFILE
    "Inappropriate ioctl for device",    // 25 ENOTTY
    "Text file busy",                    // 26 ETXTBSY
    "File too large",                    // 27 EFBIG
    "No space left on device",           // 28 ENOSPC
    "Illegal seek",                      // 29 ESPIPE
    "Read-only file system",             // 30 EROFS
    "Too many links",                    // 31 EMLINK
    "Broken pipe",                       // 32 EPIPE
    "Numerical argument out of domain",  // 33 EDOM
    "Numerical result out of range"      // 34 ERANGE
};
#endif

static char errstr[30];

int s21_sprintf(char *restrict str, const char *restrict format, ...);

char *s21_strerror(int errnum) {
  if (errnum < 0 || errnum >= ERR_COUNT) {
    s21_sprintf(errstr, "Unknown error: %d", errnum);
    return errstr;
  } else {
    return (char *)list_errors[errnum];
  }
}

void *s21_memset(void *str, int c, size_t n) {
  uchar *ptr = (uchar *)str;
  for (; n > 0; n--, ptr++) {
    *ptr = (uchar)c;
  }
  return str;
}

void *s21_memchr(const void *str, int c, size_t n) {
  const uchar *ptr = (const uchar *)str;
  for (; n > 0; n--, ptr++) {
    if (*ptr == (uchar)c) {
      return (void *)ptr;
    }
  }
  return S21_NULL;
}

int s21_memcmp(const void *str1, const void *str2, size_t n) {
  const uchar *ptr1 = (const uchar *)str1, *ptr2 = (const uchar *)str2;
  while (n > 0 && *ptr1 == *ptr2) {
    ptr1++;
    ptr2++;
    n--;
  }
  if (n == 0) {
    return 0;
  }
  return (int)*ptr1 - (int)*ptr2;
}

void *s21_memcpy(void *restrict dest, const void *restrict src, size_t n) {
  uchar *ptr1 = (uchar *)dest;
  const uchar *ptr2 = (const uchar *)src;
  for (; n > 0; n--, ptr1++, ptr2++) {
    *ptr1 = *ptr2;
  }
  return dest;
}
/*
void *s21_memccpy(void *restrict dest, const void *restrict src, int c,
                  size_t n) {
  uchar *ptr1 = (uchar *)dest;
  const uchar *ptr2 = (const uchar *)src;
  for (; n > 0; n--) {
    *ptr1 = *ptr2;
    ptr1++;
    if (*ptr2 == (uchar)c) {
      return ptr1;
    }
    ptr2++;
  }
  return S21_NULL;
}*/
/*
void *s21_memmove(void *dest, const void *src, size_t n) {
  uchar *ptr1 = (uchar *)dest;
  const uchar *ptr2 = (const uchar *)src;
  if (ptr1 < ptr2) {
    for (; n > 0; n--, ptr1++, ptr2++) {
      *ptr1 = *ptr2;
    }
  } else if (ptr1 > ptr2) {
    ptr1 += n;
    ptr2 += n;
    for (; n > 0; n--, ptr1--, ptr2--) {
      *ptr1 = *ptr2;
    }
  }
  return dest;
}*/

size_t s21_strlen(const char *s) {
  size_t len = 0;
  while (s[len] != '\0') {
    len++;
  }
  return len;
}
/*
size_t s21_strnlen(const char *s, size_t n) {
  size_t len = 0;
  while (len < n && s[len] != '\0') {
    len++;
  }
  return len;
}*/
/*
char *s21_strcpy(char *restrict dest, const char *restrict src) {
  char *ret = dest;
  for (;;) {
    *dest = *src;
    if (*src == '\0') {
      break;
    }
    dest++;
    src++;
  }
  return ret;
}*/
/*
char *s21_strcat(char *restrict dest, const char *restrict src) {
  (void)s21_strcpy(dest + s21_strlen(dest), src);
  return dest;
}*/

char *s21_strncpy(char *restrict dest, const char *restrict src, size_t n) {
  size_t i;
  char *ret = dest;
  for (i = 0; i < n;) {
    dest[i] = src[i];
    i++;
    if (src[i - 1] == '\0') {
      break;
    }
  }
  for (; i < n; i++) {
    dest[i] = '\0';
  }
  return ret;
}

char *s21_strncat(char *restrict dest, const char *restrict src, size_t n) {
  (void)s21_strlcpy(dest + s21_strlen(dest), src, n + 1);
  return dest;
}

size_t s21_strlcpy(char *restrict dst, const char *restrict src,
                   size_t dstsize) {
  size_t i;
  if (dstsize == 0) {
    return 0;
  }
  for (i = 0; i < dstsize - 1; i++) {
    dst[i] = src[i];
    if (src[i] == '\0') {
      return i;
    }
  }
  dst[i] = '\0';
  return i + s21_strlen(&src[i]);
}

/* Since the source and destination strings shouldn't overlap, they're
 * "restrict" */
/*
char *s21_strpcpy(char *restrict dst, const char *restrict src) {
  for (;;) {
    *dst = *src;
    if (*src == '\0') {
      return dst;
    }
    dst++;
    src++;
  }
}*/
/*
char *s21_strpncpy(char *restrict dst, const char *restrict src, size_t n) {
  size_t i, len;
  for (i = 0; i < n;) {
    dst[i] = src[i];
    i++;
    if (src[i - 1] == '\0') {
      break;
    }
  }
  len = i;
  for (; i < n; i++) {
    dst[i] = '\0';
  }
  return &dst[len];
}*/
/* TODO: implement the function */
/* size_t s21_strlcat(char *restrict dst, const char *restrict src,
    size_t dstsize) {
  const size_t dstlen = s21_strlen(dst);
  return SIZE_MAX;
} */
/*
int s21_strcmp(const char *s1, const char *s2) {
  while (*s1 == *s2 && *s1 != '\0') {
    s1++;
    s2++;
  }
  return (int)*s1 - (int)*s2;
}*/

int s21_strncmp(const char *s1, const char *s2, size_t n) {
  while (n > 0 && *s1 == *s2 && *s1 != '\0') {
    n--;
    s1++;
    s2++;
  }
  if (n == 0) {
    return 0;
  }
  return (int)*s1 - (int)*s2;
}

char *s21_strchr(const char *s, int c) {
  for (;;) {
    if (*s == (char)c) {
      return (char *)s;
    } else if (*s == '\0') {
      return S21_NULL;
    }
    s++;
  }
}

char *s21_strrchr(const char *s, int c) {
  size_t len = s21_strlen(s);
  for (;;) {
    if (s[len] == (char)c) {
      return (char *)&s[len];
    }
    if (len == 0) {
      return S21_NULL;
    }
    len--;
  }
}

char *s21_strstr(const char *haystack, const char *needle) {
  if (!*needle) {
    return (char *)haystack;
  }
  for (; *haystack; haystack++) {
    const char *h = haystack;
    const char *n = needle;
    while (*h && *n && *h == *n) {
      h++;
      n++;
    }
    if (!*n) {
      return (char *)haystack;
    }
  }
  return S21_NULL;
}

char *s21_strtok(char *str, const char *delim) {
  static char *next = S21_NULL;
  if (str != S21_NULL) {
    next = str;
  }
  if (next == S21_NULL) {
    return S21_NULL;
  }
  while (*next && s21_strchr(delim, *next)) {
    next++;
  }
  if (*next == '\0') {
    next = S21_NULL;
    return S21_NULL;
  }
  char *token_start = next;
  while (*next && !s21_strchr(delim, *next)) {
    next++;
  }
  if (*next) {
    *next = '\0';
    next++;
  } else {
    next = S21_NULL;
  }
  return token_start;
}

size_t s21_strcspn(const char *dst, const char *src) {
  size_t res = 0;
  for (; dst[res] != '\0'; res++) {
    size_t j;
    for (j = 0; src[j] != '\0'; j++) {
      if (dst[res] == src[j]) {
        return res;
      }
    }
  }
  return res;
}

char *s21_strpbrk(const char *dst, const char *breakset) {
  char c;
  for (; (c = *dst) != '\0'; dst++) {
    size_t i = 0;
    for (; breakset[i] != '\0'; i++) {
      if (c == breakset[i]) {
        return (char *)dst;
      }
    }
  }
  return S21_NULL;
}

int s21_isdigit(int c) { return c >= '0' && c <= '9'; }

int s21_isxdigit(int c) {
  return s21_isdigit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'Z');
}

int s21_isupper(int c) { return c >= 'A' && c <= 'Z'; }

int s21_islower(int c) { return c >= 'a' && c <= 'z'; }

int s21_isalpha(int c) { return s21_islower(c) || s21_isupper(c); }

int s21_isalnum(int c) { return s21_isalpha(c) || s21_isdigit(c); }

int s21_iscntrl(int c) { return (c >= 0x00 && c <= 0x1F) || c == 0x7F; }

int s21_isspace(int c) {
  switch (c) {
    case ' ':
    case '\f':
    case '\n':
    case '\r':
    case '\t':
    case '\v':
      return 1;
    default:
      return 0;
  }
}

int s21_tolower(int c) { return s21_isupper(c) ? c - 'A' + 'a' : c; }

int s21_toupper(int c) { return s21_islower(c) ? c - 'a' + 'A' : c; }
/*
int s21_atoi(const char *str) {
  * If the value of the result cannot be represented, i.e. the converted value
   * falls out of range of the corresponding return type, the behavior is
   * undefined. *
  * So, I shouldn't care about integer overflow *
  uchar sign;
  int res = 0;
  if (*str == '+') {
    sign = 1;
    str++;
  } else if (*str == '-') {
    sign = 0;
    str++;
  } else {
    sign = 1;
  }
  for (; s21_isdigit(*str); str++) {
    res = res * 10 + *str - '0';
  }
  return sign ? res : -res;
}*/
/*
long s21_atol(const char *str) {
  uchar sign;
  long res = 0;

  if (*str == '+') {
    sign = 1;
    str++;
  } else if (*str == '-') {
    sign = 0;
    str++;
  } else {
    sign = 1;
  }
  for (; s21_isdigit(*str); str++) {
    res = res * 10 + *str - '0';
  }
  return sign ? res : -res;
}*/

static int s21_isdigit_base(int c, int base) {
  if (base <= 10) {
    return c >= '0' && c <= base + '0';
  } else {
    if (s21_isdigit(c)) {
      return 1;
    }
    c = s21_tolower(c);
    return c >= 'a' && c <= 'a' + base - 10;
  }
}

static unsigned s21_char2uint(int c) {
  return s21_isdigit(c) ? c - '0' : s21_tolower(c) - 'a' + 10;
}

int s21_int_max(int a, int b) { return a > b ? a : b; }

int s21_int_min(int a, int b) { return a < b ? a : b; }

long s21_strtol(const char *restrict str, char **restrict str_end, int base) {
  uchar sign, range_error; /* 1 = '+', 0 = '-' */
  unsigned long res;

  if (base < 0 || base == 1 || base > 36) {
    return 0;
  }
  if (*str == '+') {
    sign = 1;
    str++;
  } else if (*str == '-') {
    sign = 0;
    str++;
  } else {
    sign = 1;
  }
  if (base == 0) {
    if (*str == '0') {
      str++;
      if (*str == 'x' || *str == 'X') {
        str++;
        base = 16;
      } else {
        base = 8;
      }
    } else {
      base = 10;
    }
  }
  for (; s21_isspace(*str); str++) {
  }
  for (range_error = 0, res = 0; s21_isdigit_base(*str, base); str++) {
    const unsigned long prev_val = res;
    const unsigned long new_val = res * (unsigned)base + s21_char2uint(*str);
    if (new_val < prev_val) { /* unsigned overflow */
      range_error = 1;
    }
    res = new_val;
  }
  if (str_end != S21_NULL) {
    *str_end = (char *)str;
  }
  if (range_error || (sign && res > LONG_MAX) ||
      (!sign && res > ((unsigned long)LONG_MAX) + 1)) {
    errno = ERANGE;
    return sign ? LONG_MAX : LONG_MIN;
  }
  return sign ? (long)res : -(long)res;
}

unsigned long s21_strtoul(const char *restrict str, char **restrict str_end,
                          int base) {
  uchar sign, range_error;
  unsigned long res;
  if (base < 0 || base == 1 || base > 36) {
    return 0;
  }
  if (*str == '+') {
    sign = 1;
    str++;
  } else if (*str == '-') {
    sign = 0;
    str++;
  } else {
    sign = 1;
  }
  if (base == 0) {
    if (*str == '0') {
      str++;
      if (*str == 'x' || *str == 'X') {
        str++;
        base = 16;
      } else {
        base = 8;
      }
    } else {
      base = 10;
    }
  }
  for (; s21_isspace(*str); str++) {
  }
  for (range_error = 0, res = 0; s21_isdigit_base(*str, base); str++) {
    const unsigned long prev_val = res;
    const unsigned long new_val = res * (unsigned)base + s21_char2uint(*str);
    if (new_val <= prev_val) { /* unsigned overflow */
      range_error = 1;
    }
    res = new_val;
  }
  if (str_end != S21_NULL) {
    *str_end = (char *)str;
  }
  if (range_error) {
    errno = ERANGE;
    return ULONG_MAX;
  }
  return sign ? res : -res;
}

void s21_reverse(char *s) {
  size_t i, j;
  char c;
  for (i = 0, j = s21_strlen(s) - 1; i < j; i++, j--) {
    c = s[i];
    s[i] = s[j];
    s[j] = c;
  }
}

static char s21_dig2char(int dig, int lowercase) {
  if (dig < 10) {
    return dig + '0';
  }
  return dig - 10 + (lowercase ? 'a' : 'A');
}

static char *s21_sprintf_print_ul(unsigned long n, char *s, int base,
                                  int lowercase) {
  char buffer[20]; /* log10(ULONG_MAX) = 20 */
  int i = 0;
  do {
    buffer[i++] = s21_dig2char(n % base, lowercase);
    /* printf("ul: c = %c, n = %lu\n", buffer[i - 1], n); */
    n /= base;
  } while (n > 0);
  /* printf("i = %d\n", i); */
  while (i > 0) {
    *(s++) = buffer[--i];
    /* printf("ul: %c is printed\n", *(s - 1)); */
  }
  return s;
}

enum s21_prtf_flag {
  S21_PRTF_MINUS = 1,
  S21_PRTF_PLUS = 2,
  S21_PRTF_SPACE = 4,
  S21_PRTF_HASH = 8,
  S21_PRTF_ZERO = 0x10,
  S21_PRTF_NONE = 0
};

uchar s21_sprintf_get_flag(char c) {
  switch (c) {
    case '-':
      return S21_PRTF_MINUS;
    case '+':
      return S21_PRTF_PLUS;
    case ' ':
      return S21_PRTF_SPACE;
    case '#':
      return S21_PRTF_HASH;
    case '0':
      return S21_PRTF_ZERO;
    default:
      return S21_PRTF_NONE;
  }
}

static char *s21_sprintf_print_char_times(char *str, char c, int times) {
  while (times > 0) {
    *(str++) = c;
    times--;
  }
  return str;
}

static int s21_sprintf_print_percent(char *str, uchar flags, int width) {
  char filler = ' ';
  /* '0' is stronger than ' ' */
  if (flags & S21_PRTF_ZERO && !(flags & S21_PRTF_MINUS)) {
    filler = '0';
  }
  if (flags & S21_PRTF_MINUS) {
    *(str++) = '%';
  }
  width = s21_int_max(width, 1);
  str = s21_sprintf_print_char_times(str, filler, width - 1);
  if (!(flags & S21_PRTF_MINUS)) {
    *str = '%';
  }
  return width;
}

static int s21_sprintf_print_char(char *str, uchar flags, int width,
                                  char length, va_list ap) {
  char filler = ' ';
  width = s21_int_max(width, 1);
  if (flags & S21_PRTF_ZERO && !(flags & S21_PRTF_MINUS)) {
    filler = '0';
  }
  if (length == 'l') {
    /* TODO: I think, this implementation is incorrect */
    /* actually, I don't fully understand how it works but on Mac
     * sprintf(str, "%lc", L'a') produces "a" (with '\0')
     * but with emojis it produces nothing (empty string)
     */
    /* mbstate_t state;
     * size_t ret;
     * wchar_t *c = va_arg(ap, wchar_t *);
     * memset(&state, 0, sizeof state);
     * errno = 0;
     * ret = wcrtomb(str,
     */
  } else {
    const int c = va_arg(ap, int);
    if (flags & S21_PRTF_MINUS) {
      *(str++) = (char)c;
    }
    str = s21_sprintf_print_char_times(str, filler, width - 1);
    if (!(flags & S21_PRTF_MINUS)) {
      *str = (char)c;
    }
  }
  return width;
}

static int s21_get_ulong_dig_cnt(unsigned long num, unsigned base) {
  int cnt;
  if (num == 0) {
    return 1;
  }
  for (cnt = 0; num != 0; num /= base, cnt++) {
  }
  return cnt;
}

static int s21_sprintf_get_chars_int(long num, uchar flags, int precision,
                                     int base) {
  int digs, need_sign;
  int res = 0;
  if (num < 0) {
    need_sign = 1;
    num = -num;
  } else {
    need_sign = (flags & S21_PRTF_PLUS) ? 1 : 0;
  }
  res += need_sign;
  if (!need_sign && flags & S21_PRTF_SPACE) {
    res++; /* place space */
  }
  if (num == 0 && precision == 0) { /* print nothing */
    return res;
  }
  digs = s21_get_ulong_dig_cnt(num, base);
  if (digs < precision) {
    digs = precision;
  }
  res += digs;
  return res;
}

static char *s21_sprintf_print_int(char *str, long num, uchar flags,
                                   int precision, int base, int lowercase) {
  int digs;
  if (num < 0) {
    *(str++) = '-';
    num = -num;
  } else if (flags & S21_PRTF_PLUS) {
    *(str++) = '+';
  } else if (flags & S21_PRTF_SPACE) {
    *(str++) = ' ';
  }
  if (num == 0 && precision == 0) {
    return str;
  }
  digs = s21_get_ulong_dig_cnt(num, base);
  str = s21_sprintf_print_char_times(str, '0', precision - digs);
  str = s21_sprintf_print_ul(num, str, base, lowercase);
  return str;
}

static int s21_sprintf_print_decimal(char *str, uchar flags, int width,
                                     int precision, char length, va_list ap) {
  char filler = ' ';
  int num_len;
  long val;
  if (flags & S21_PRTF_ZERO && !(flags & S21_PRTF_MINUS) && precision == -1) {
    filler = '0';
  }
  if (precision == -1) {
    precision = 1;
  }
  switch (length) {
    case 'h':
    case '\0':
      val = va_arg(ap, int);
      break;
    case 'l':
      val = va_arg(ap, long);
      break;
  }
  num_len = s21_sprintf_get_chars_int(val, flags, precision, 10);
  width = s21_int_max(width, num_len);
  if (flags & S21_PRTF_MINUS) {
    str = s21_sprintf_print_int(str, val, flags, precision, 10, 0);
  }
  str = s21_sprintf_print_char_times(str, filler, width - num_len);
  if (!(flags & S21_PRTF_MINUS)) {
    str = s21_sprintf_print_int(str, val, flags, precision, 10, 0);
  }
  return width;
}

static int s21_sprintf_get_chars_uint(unsigned long num, int precision,
                                      int base) {
  int digs;
  if (precision == 0 && num == 0) {
    return 0;
  }
  digs = s21_get_ulong_dig_cnt(num, base);
  return s21_int_max(digs, precision);
}

static char *s21_sprintf_print_uint(char *str, unsigned long num, int precision,
                                    unsigned base, int lowercase) {
  int digs;
  if (num == 0 && precision == 0) {
    return str;
  }
  digs = s21_get_ulong_dig_cnt(num, base);
  /* printf("uint: num = %lu, digs = %d, precision = %d\n", num, digs,
   * precision); */
  str = s21_sprintf_print_char_times(str, '0', precision - digs);
  str = s21_sprintf_print_ul(num, str, base, lowercase);
  return str;
}

static int s21_sprintf_print_unsigned(char *str, uchar flags, int width,
                                      int precision, char length, va_list ap) {
  char filler = ' ';
  unsigned long val;
  int num_len;
  if (flags & S21_PRTF_ZERO && !(flags & S21_PRTF_MINUS) && precision == -1) {
    filler = '0';
  }
  if (precision == -1) {
    precision = 1;
  }
  switch (length) {
    case 'h':
    case '\0':
      val = va_arg(ap, unsigned);
      break;
    case 'l':
      val = va_arg(ap, unsigned long);
      break;
  }
  num_len = s21_sprintf_get_chars_uint(val, precision, 10);
  width = s21_int_max(width, num_len);
  if (flags & S21_PRTF_MINUS) {
    str = s21_sprintf_print_uint(str, val, precision, 10, 0);
  }
  str = s21_sprintf_print_char_times(str, filler, width - num_len);
  if (!(flags & S21_PRTF_MINUS)) {
    str = s21_sprintf_print_uint(str, val, precision, 10, 0);
  }
  return width;
}

static int s21_sprintf_print_octal(char *str, uchar flags, int width,
                                   int precision, char length, va_list ap) {
  char filler = ' ';
  unsigned long val;
  int num_len;
  switch (length) {
    case 'h':
    case '\0':
      val = va_arg(ap, unsigned);
      break;
    case 'l':
      val = va_arg(ap, unsigned long);
      break;
  }
  if (flags & S21_PRTF_ZERO && !(flags & S21_PRTF_MINUS) && precision == -1) {
    filler = '0';
  }
  if (precision == -1) {
    precision = 1;
  }
  if (flags & S21_PRTF_HASH) {
    if (val == 0 && precision == 0) {
      precision = 1; /* just print '0' */
    } else {
      const int dig_cnt = s21_get_ulong_dig_cnt(val, 8);
      precision = s21_int_max(precision, dig_cnt + 1);
    }
  }
  num_len = s21_sprintf_get_chars_uint(val, precision, 8);
  width = s21_int_max(width, num_len);
  if (flags & S21_PRTF_MINUS) {
    str = s21_sprintf_print_uint(str, val, precision, 8, 0);
  }
  str = s21_sprintf_print_char_times(str, filler, width - num_len);
  if (!(flags & S21_PRTF_MINUS)) {
    str = s21_sprintf_print_uint(str, val, precision, 8, 0);
  }
  return width;
}

static int s21_sprintf_print_hexadecimal(char *str, uchar flags, int width,
                                         int precision, char length,
                                         int lowercase, va_list ap) {
  char filler = ' ';
  unsigned long val;
  int num_len;
  if (flags & S21_PRTF_ZERO && !(flags & S21_PRTF_MINUS) && precision == -1) {
    filler = '0';
  }
  if (precision == -1) {
    precision = 1;
  }
  switch (length) {
    case 'h':
    case '\0':
      val = va_arg(ap, unsigned);
      break;
    case 'l':
      val = va_arg(ap, unsigned long);
      break;
  }
  num_len = s21_sprintf_get_chars_uint(val, precision, 16);
  if (flags & S21_PRTF_HASH && precision != 0) {
    num_len += 2;
  }
  width = s21_int_max(width, num_len);
  if (flags & S21_PRTF_MINUS) {
    if (flags & S21_PRTF_HASH && precision != 0) {
      *(str++) = '0';
      *(str++) = lowercase ? 'x' : 'X';
    }
    str = s21_sprintf_print_uint(str, val, precision, 16, lowercase);
  }
  str = s21_sprintf_print_char_times(str, filler, width - num_len);
  if (!(flags & S21_PRTF_MINUS)) {
    if (flags & S21_PRTF_HASH && precision != 0) {
      *(str++) = '0';
      *(str++) = lowercase ? 'x' : 'X';
    }
    str = s21_sprintf_print_uint(str, val, precision, 16, lowercase);
  }
  return width;
}

static void s21_sprintf_chars_written(int written, char length, va_list ap) {
  switch (length) {
    case 'h': {
      short *res = va_arg(ap, short *);
      *res = (short)written;
    } break;
    case '\0': {
      int *res = va_arg(ap, int *);
      *res = written;
    } break;
    case 'l': {
      long *res = va_arg(ap, long *);
      *res = written;
    } break;
  }
}

static char *s21_sprintf_print_string_prefix(char *restrict str,
                                             const char *restrict val,
                                             int str_len) {
  while (str_len > 0 /* && *val != '\0'*/) {
    /* '\0' checking isn't needed since val contains no '\0' */
    *(str++) = *(val++);
    str_len--;
  }
  return str;
}

static int s21_sprintf_print_string(char *restrict str, uchar flags, int width,
                                    int precision, char length, va_list ap) {
  char filler = ' ';
  int str_len;
  if (flags & S21_PRTF_ZERO && !(flags & S21_PRTF_MINUS) && precision == -1) {
    filler = '0';
  } else {
  }
  if (precision == -1) {
    precision = INT_MAX;
  }
  if (length == 'l') {
    /* TODO: print a wide string */
  } else {
    const char *restrict val = va_arg(ap, const char *restrict);
    str_len = s21_int_min(s21_strlen(val), precision);
    width = s21_int_max(width, str_len);
    if (flags & S21_PRTF_MINUS) {
      str = s21_sprintf_print_string_prefix(str, val, str_len);
    }
    str = s21_sprintf_print_char_times(str, filler, width - str_len);
    if (!(flags & S21_PRTF_MINUS)) {
      str = s21_sprintf_print_string_prefix(str, val, str_len);
    }
  }
  return width;
}

static void s21_get_int_frac_sign(long double val, int precision, int *negative,
                                  unsigned long *whole, unsigned *whole_size,
                                  unsigned long *frac, unsigned *frac_size) {
  unsigned long f = 0;
  unsigned d = 0;
  if (val < 0) {
    val = -val;
    *negative = 1;
  } else {
    *negative = 0;
  }
  *whole = (unsigned)val;
  *whole_size = s21_get_ulong_dig_cnt(*whole, 10);
  val -= (unsigned)val;
  if (val == 0) {
    *frac = 0;
    *frac_size = 1;
    return;
  }
  for (; val != 0 && precision > 0; precision--, d++) {
    val *= 10;
    /* printf("precision = %d, val = %lf, f = %lu, d = %u"
        "(unsigned)val = %u\n",
        precision, val, f, d, (unsigned)val); */
    f = 10 * f + (unsigned)val;
    val -= (unsigned)val;
  }
  *frac = (val >= 0.5 ? f + 1 : f);
  /* printf("*frac = %lu\n", *frac); */
  *frac_size = d;
}

static int s21_sprintf_get_float_len(uchar flags, unsigned precision,
                                     int negative, unsigned whole_size) {
  int res = 0;
  if (negative || flags & S21_PRTF_PLUS || flags & S21_PRTF_SPACE) {
    res++; /* '-', '+', or ' ' */
  }
  res += whole_size;
  if (precision == 0) {
    if (flags & S21_PRTF_HASH) {
      res++; /* '.' */
    }
  } else {
    res += precision + 1;
  }
  return res;
}

static char *s21_sprintf_float_out(char *str, uchar flags, int precision,
                                   int negative, unsigned long whole,
                                   unsigned long frac, unsigned frac_size) {
  if (negative) {
    *(str++) = '-';
  } else if (flags & S21_PRTF_PLUS) {
    *(str++) = '+';
  } else if (flags & S21_PRTF_SPACE) {
    *(str++) = ' ';
  }
  str = s21_sprintf_print_ul(whole, str, 10, 0);
  if (precision == 0 && !(flags & S21_PRTF_HASH)) {
    return str;
  }
  *(str++) = '.';
  str = s21_sprintf_print_uint(str, frac, frac_size, 10, 0);
  str = s21_sprintf_print_char_times(str, '0', precision - frac_size);
  return str;
}

static int s21_sprintf_print_float(char *str, uchar flags, int width,
                                   int precision, char length, va_list ap) {
  long double val;
  int negative, num_len;
  unsigned long whole, frac;
  unsigned whole_size, frac_size;
  char filler = ' ';
  switch (length) {
    case 'h':
    case '\0':
      val = va_arg(ap, double);
      break;
    case 'l':
      val = va_arg(ap, long double);
      break;
  }
  if (flags & S21_PRTF_ZERO && !(flags & S21_PRTF_PLUS)) {
    filler = '0';
  }
  if (precision == -1) {
    precision = 6;
  }
  s21_get_int_frac_sign(val, precision, &negative, &whole, &whole_size, &frac,
                        &frac_size);
  num_len = s21_sprintf_get_float_len(flags, precision, negative, whole_size);
  width = s21_int_max(width, num_len);
  /*printf("flt: precision = %d, negative = %d, whole = %lu, whole_size = %u"
      ", frac = %lu, frac_size = %u, num_len = %d, width = %d\n",
      precision, negative, whole, whole_size, frac, frac_size, num_len, width);
      */
  if (flags & S21_PRTF_MINUS) {
    str = s21_sprintf_float_out(str, flags, precision, negative, whole, frac,
                                frac_size);
  }
  str = s21_sprintf_print_char_times(str, filler, width - num_len);
  if (!(flags & S21_PRTF_MINUS)) {
    str = s21_sprintf_float_out(str, flags, precision, negative, whole, frac,
                                frac_size);
  }
  return width;
}

/* TODO: implement this function */
/* static int s21_sprintf_print_exponential(char *str, uchar flags, int width,
    int precision, char length, int lowercase, va_list ap) {
  long double val;
  char filler = ' ';
  switch (length) {
  case 'h':
  case '\0':
    val = va_arg(ap, double);
    break;
  case 'l':
    val = va_arg(ap, long double);
    break;
  }
  return 0;
}*/

static int s21_sprintf_parse_format(char *restrict str,
                                    const char *restrict format,
                                    char **restrict str_end, int written,
                                    va_list ap) {
  uchar flags = 0;
  int width = -1;
  int precision = -1;
  char length = '\0';
  int res;
  {
    uchar t;
    while ((t = s21_sprintf_get_flag(*format)) != S21_PRTF_NONE) {
      flags |= t;
      format++;
    }
  }
  if (*format == '*') { /* size is specified */
    width = va_arg(ap, int);
    format++;
  } else if (s21_isdigit(*format)) {
    char *width_end;
    long num;
    errno = 0;
    num = s21_strtol(format, &width_end, 10);
    if (errno == ERANGE || num < 0 || num > INT_MAX) {
      /* incorrect size! */
    } else {
      width = (int)num;
    }
    format = width_end;
  }
  if (*format == '.') { /* precision is specified */
    format++;
    if (*format == '*') {
      precision = va_arg(ap, int);
      format++;
    } else if (s21_isdigit(*format)) {
      char *precision_end;
      long num;
      errno = 0;
      num = s21_strtol(format, &precision_end, 10);
      if (errno == ERANGE || num > INT_MAX) {
        /* incorrect precision! */
      } else if (num < 0) { /* ignore it */
      } else {
        precision = (int)num;
      }
      format = precision_end;
    } else {
      precision = 0;
    }
  }
  switch (*format) {
    case 'h':
    case 'l':
    case 'L': /* a length modifier is specified */
      length = *format;
      format++;
  }
  switch (*format) { /* conversion format specifier */
    case '%':
      res = s21_sprintf_print_percent(str, flags, width);
      break;
    case 'c':
      res = s21_sprintf_print_char(str, flags, width, length, ap);
      break;
    case 'd':
    case 'i':
      res = s21_sprintf_print_decimal(str, flags, width, precision, length, ap);
      break;
    case 'u':
      res =
          s21_sprintf_print_unsigned(str, flags, width, precision, length, ap);
      break;
    case 'o':
      res = s21_sprintf_print_octal(str, flags, width, precision, length, ap);
      break;
    case 'x':
    case 'X':
      res = s21_sprintf_print_hexadecimal(str, flags, width, precision, length,
                                          *format == 'x', ap);
      break;
    case 'n':
      res = 0;
      s21_sprintf_chars_written(written, length, ap);
      break;
    case 's':
      res = s21_sprintf_print_string(str, flags, width, precision, length, ap);
      break;
    case 'p':
      /* actually it's implementation-defined, but on Mac
       * sizeof (long) == sizeof (void *), and as FreeBSD man says,
       * printf("%p") is the same as printf("%#lx") */
      res = s21_sprintf_print_hexadecimal(str, flags | S21_PRTF_HASH, width,
                                          precision, 'l', 1, ap);
      break;
    case 'f':
    case 'F':
      res = s21_sprintf_print_float(str, flags, width, precision, length, ap);
      break;
    case 'e':
    case 'E':
      /* res = s21_sprintf_print_exponential(str, flags, width, precision,
       *length, format == 'e', ap); */
    /* TODO: add other format specifiers */
    case '\0':
      res = 0;
      *str_end = (char *)format;
      return res;
    default:
      /* UB, do nothing */
      res = 0;
  }
  format++;
  *str_end = (char *)format;
  return res;
}

int s21_sprintf(char *restrict str, const char *restrict format, ...) {
  va_list ap;
  int res = 0;

  va_start(ap, format);
  for (;;) {
    if (*format == '%') {
      int n;
      format++;
      n = s21_sprintf_parse_format(str, format, (char **restrict)&format, res,
                                   ap);
      res += n;
      str += n;
    } else {
      *str = *format;
      if (*format == '\0') {
        break;
      }
      res++;
      str++;
      format++;
    }
  }
  va_end(ap);
  return res;
}

void *s21_to_upper(const char *str) {
  const size_t len = s21_strlen(str);
  size_t i = 0;
  char *res = malloc(len + 1);
  if (res != NULL) {
    for (i = 0; i < len; i++) {
      res[i] = s21_toupper(str[i]);
    }
    res[len] = '\0';
  }
  return res;
}

void *s21_to_lower(const char *str) {
  const size_t len = s21_strlen(str);
  size_t i = 0;
  char *res = malloc(len + 1);
  if (res != NULL) {
    for (i = 0; i < len; i++) {
      res[i] = s21_tolower(str[i]);
    }
    res[len] = '\0';
  }
  return res;
}

void *s21_insert(const char *src, const char *str, size_t start_index) {
  const size_t src_len = s21_strlen(src), str_len = s21_strlen(str);
  char *res;
  size_t i;
  if (start_index > src_len) {
    return S21_NULL;
  }
  if ((res = malloc(src_len + str_len + 1)) == NULL) {
    return S21_NULL;
  }
  for (i = 0; i < start_index; i++) {
    res[i] = src[i];
  }
  for (; i < start_index + str_len; i++) {
    res[i] = str[i - start_index];
  }
  for (; i <= src_len + str_len; i++) {
    res[i] = src[i - str_len];
  }
  return res;
}

static int s21_char_in_str(char c, const char *str) {
  if (c == '\0') {
    return 0; /* or return 1? */
  }
  for (; *str != '\0'; str++) {
    if (c == *str) {
      return 1;
    }
  }
  return 0;
}

void *s21_trim(const char *src, const char *trim_chars) {
  const size_t src_len = s21_strlen(src);
  size_t i, j, size;
  char *res;
  if (src_len == 0) {
    res = malloc(1);
    if (res != NULL) {
      *res = '\0';
    }
    return res;
  }
  for (i = 0; i < src_len && s21_char_in_str(src[i], trim_chars); i++) {
  }
  for (j = src_len - 1;;) {
    if (j == 0 || !s21_char_in_str(src[j], trim_chars)) {
      break;
    }
    j--;
  }
  size = (i >= j ? 0 : j - i);
  if ((res = malloc(size + 1)) != NULL) {
    size_t k;
    for (k = i; k <= j; k++) {
      res[k - i] = src[k];
    }
  }
  return res;
}

#undef size_t
