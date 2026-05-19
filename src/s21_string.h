#ifndef S21_STRING_H_
#define S21_STRING_H_

#if __STDC_VERSION__ >= 199901L
typedef unsigned long long s21_size;
#else
typedef unsigned long s21_size;
#define restrict
#endif /* __STDC_VERSION__ */

#define S21_NULL 0
#define size_t s21_size
void *s21_memchr(const void *str, int c, size_t n);
int s21_memcmp(const void *str1, const void *str2, size_t n);
void *s21_memcpy(void *restrict dest, const void *restrict src, size_t n);
void *s21_memset(void *str, int c, size_t n);
void *s21_memccpy(void *restrict dest, const void *restrict src, int c,
                  size_t n);
char *s21_strncat(char *restrict dest, const char *restrict src, size_t n);
char *s21_strchr(const char *str, int c);
char *s21_strrchr(const char *str, int c);
int s21_strncmp(const char *str1, const char *str2, size_t n);
char *s21_strncpy(char *restrict dest, const char *restrict src, size_t n);
size_t s21_strcspn(const char *str1, const char *str2);
char *s21_strerror(int errnum);
size_t s21_strlen(const char *str);
char *s21_strpbrk(const char *str1, const char *str2);
char *s21_strstr(const char *haystack, const char *needle);
char *s21_strtok(char *restrict str, const char *restrict delim);

int s21_sprintf(char *str, const char *format, ...);

void *s21_to_upper(const char *str);
void *s21_to_lower(const char *str);
void *s21_insert(const char *src, const char *str, size_t start_index);
void *s21_trim(const char *src, const char *trim_chars);

/* Extra functions */
void *s21_memccpy(void *restrict dest, const void *restrict src, int c,
                  size_t n);
void *s21_memmove(void *dest, const void *src, size_t n);
size_t s21_strnlen(const char *s, size_t n);
char *s21_strcpy(char *restrict dest, const char *restrict src);
char *s21_strcat(char *restrict dest, const char *restrict src);
size_t s21_strlcpy(char *restrict dst, const char *restrict src,
                   size_t dstsize);
char *s21_strpcpy(char *restrict dst, const char *restrict src);
char *s21_strpncpy(char *restrict dst, const char *restrict src, size_t len);
int s21_strcmp(const char *s1, const char *s2);
size_t s21_strlcat(char *restrict dst, const char *restrict src,
                   size_t dstsize);
#undef size_t

#if __STDC_VERSION__ < 199901L
#undef restrict
#endif /* __STDC_VERSION__ */

#endif /* S21_STRING_H_ */
