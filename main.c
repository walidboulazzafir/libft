#include "libft.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_failures = 0;

static void print_hex_bytes(const void *buf, size_t n)
{
	const unsigned char *p = (const unsigned char *)buf;
	size_t i;

	printf("[");
	for (i = 0; i < n; i++)
	{
		printf("%02X%s", p[i], (i + 1 < n) ? "," : "");
	}
	printf("]");
}

static void check_int_case(const char *name, const char *input, int got, int expected)
{
	int ok = (got == expected);

	printf("CASE %s input=%s | libc=%d | ft=%d | %s\n", name, input, expected, got, ok ? "OK" : "KO");
	if (!ok)
	{
		printf("FAIL: %s | got=%d expected=%d\n", name, got, expected);
		g_failures++;
	}
}

static void check_int(const char *name, int got, int expected)
{
	int ok = (got == expected);

	printf("CASE %s | libc=%d | ft=%d | %s\n", name, expected, got, ok ? "OK" : "KO");
	if (!ok)
	{
		printf("FAIL: %s | got=%d expected=%d\n", name, got, expected);
		g_failures++;
	}
}

static void check_size_t_case(const char *name, const char *input, size_t got, size_t expected)
{
	int ok = (got == expected);

	printf("CASE %s input=%s | libc=%zu | ft=%zu | %s\n", name, input, expected, got, ok ? "OK" : "KO");
	if (!ok)
	{
		printf("FAIL: %s | got=%zu expected=%zu\n", name, got, expected);
		g_failures++;
	}
}

static void check_ptr(const char *name, const void *got, const void *expected)
{
	int ok = (got == expected);

	printf("CASE %s | libc=%p | ft=%p | %s\n", name, expected, got, ok ? "OK" : "KO");
	if (!ok)
	{
		printf("FAIL: %s | got=%p expected=%p\n", name, got, expected);
		g_failures++;
	}
}

static void check_mem(const char *name, const void *got, const void *expected, size_t n)
{
	int ok = (memcmp(got, expected, n) == 0);

	printf("CASE %s | libc=", name);
	print_hex_bytes(expected, n);
	printf(" | ft=");
	print_hex_bytes(got, n);
	printf(" | %s\n", ok ? "OK" : "KO");
	if (!ok)
	{
		printf("FAIL: %s | memory mismatch\n", name);
		g_failures++;
	}
}

static void check_str_case(const char *name, const char *input, const char *got, const char *expected)
{
	int ok = (strcmp(got, expected) == 0);

	printf("CASE %s input=%s | libc='%s' | ft='%s' | %s\n", name, input, expected, got, ok ? "OK" : "KO");
	if (!ok)
	{
		printf("FAIL: %s | got='%s' expected='%s'\n", name, got, expected);
		g_failures++;
	}
}

static void check_str(const char *name, const char *got, const char *expected)
{
	int ok = (strcmp(got, expected) == 0);

	printf("CASE %s | libc='%s' | ft='%s' | %s\n", name, expected, got, ok ? "OK" : "KO");
	if (!ok)
	{
		printf("FAIL: %s | got='%s' expected='%s'\n", name, got, expected);
		g_failures++;
	}
}

static void check_bool(const char *name, int got, int expected)
{
	int ok = (got == expected);

	printf("CASE %s | libc=%d | ft=%d | %s\n", name, expected, got, ok ? "OK" : "KO");
	if (!ok)
	{
		printf("FAIL: %s | got=%d expected=%d\n", name, got, expected);
		g_failures++;
	}
}

static size_t ref_strlcpy(char *dst, const char *src, size_t size)
{
	size_t src_len;

	src_len = strlen(src);
	if (size == 0)
		return (src_len);
	if (src_len + 1 < size)
	{
		memcpy(dst, src, src_len + 1);
		return (src_len);
	}
	memcpy(dst, src, size - 1);
	dst[size - 1] = '\0';
	return (src_len);
}

static size_t ref_strlcat(char *dst, const char *src, size_t size)
{
	size_t dst_len;
	size_t src_len;
	size_t available;

	dst_len = strlen(dst);
	src_len = strlen(src);
	if (size <= dst_len)
		return (src_len + size);
	available = size - dst_len;
	if (available > 0)
	{
		if (src_len + 1 < available)
		{
			memcpy(dst + dst_len, src, src_len + 1);
			return (dst_len + src_len);
		}
		memcpy(dst + dst_len, src, available - 1);
		dst[size - 1] = '\0';
	}
	return (dst_len + src_len);
}

static char *ref_strnstr(const char *big, const char *little, size_t len)
{
	size_t little_len;
	size_t i;

	if (*little == '\0')
		return ((char *)big);
	little_len = strlen(little);
	if (little_len > len)
		return (NULL);
	for (i = 0; i + little_len <= len; i++)
	{
		if (memcmp(big + i, little, little_len) == 0)
			return ((char *)(big + i));
	}
	return (NULL);
}

static void test_ctypes(void)
{
	unsigned int c;

	for (c = 0; c <= 255; c++)
	{
		unsigned char uc = (unsigned char)c;
		check_int_case("ft_isalpha", (char[2]){uc, '\0'}, ft_isalpha(uc), isalpha(uc) != 0);
		check_int_case("ft_isdigit", (char[2]){uc, '\0'}, ft_isdigit(uc), isdigit(uc) != 0);
		check_int_case("ft_isalnum", (char[2]){uc, '\0'}, ft_isalnum(uc), isalnum(uc) != 0);
		check_int_case("ft_isascii", (char[2]){uc, '\0'}, ft_isascii(uc), isascii(uc) != 0);
		check_int_case("ft_isprint", (char[2]){uc, '\0'}, ft_isprint(uc), isprint(uc) != 0);
		check_int_case("ft_toupper", (char[2]){uc, '\0'}, ft_toupper(uc), (int)toupper(uc));
		check_int_case("ft_tolower", (char[2]){uc, '\0'}, ft_tolower(uc), (int)tolower(uc));
	}
}

static void test_atoi(void)
{
	const char *tests[] = {
		"0", "-0", "+0", "42", "-42", "+42", "2147483647", "-2147483648",
		"2147483648", "-2147483649", "000123", "-000123", "\t\n\r\v\f 123",
		"  +123", "  -123", "abc", "123abc", "-123abc", "+123abc", "--123",
		"++123", "  -+123", "  + -123", "9223372036854775807", "-9223372036854775808",
		"\0", "  \t\n\r\v\f  "
	};
	int i;

	for (i = 0; i < (int)(sizeof(tests) / sizeof(tests[0])); i++)
		check_int_case("ft_atoi", tests[i], ft_atoi(tests[i]), atoi(tests[i]));
}

static void test_strlen_strncmp(void)
{
	char a1[] = "";
	char a2[] = "abc";
	char a3[] = "abcdef";
	char a4[] = "abcde";
	char b1[] = "abc";
	char b2[] = "abd";
	char b4[] = "abc\0def";

	check_size_t_case("ft_strlen empty", a1, ft_strlen(a1), strlen(a1));
	check_size_t_case("ft_strlen normal", a2, ft_strlen(a2), strlen(a2));
	check_size_t_case("ft_strlen long", a3, ft_strlen(a3), strlen(a3));
	check_size_t_case("ft_strlen with null", b4, ft_strlen(b4), strlen(b4));
	check_int_case("ft_strncmp zero", "abc vs abc", ft_strncmp(a2, b1, 0), strncmp(a2, b1, 0));
	check_int_case("ft_strncmp same", "abc vs abc len=3", ft_strncmp(a2, b1, 3), strncmp(a2, b1, 3));
	check_int_case("ft_strncmp diff", "abc vs abd len=3", ft_strncmp(a2, b2, 3), strncmp(a2, b2, 3));
	check_int_case("ft_strncmp shorter", "abcdef vs abcde len=6", ft_strncmp(a3, a4, 6), strncmp(a3, a4, 6));
}

static void test_memset_bzero(void)
{
	char s1[32];
	char s2[32];
	int i;

	for (i = 0; i < 32; i++)
	{
		s1[i] = (char)(i + 1);
		s2[i] = (char)(i + 1);
	}
	ft_memset(s1, 0, 0);
	memset(s2, 0, 0);
	check_mem("ft_memset zero len", s1, s2, 32);

	for (i = 0; i < 32; i++)
	{
		s1[i] = (char)(i + 1);
		s2[i] = (char)(i + 1);
	}
	ft_memset(s1, 'A', 10);
	memset(s2, 'A', 10);
	check_mem("ft_memset char", s1, s2, 32);

	for (i = 0; i < 32; i++)
	{
		s1[i] = (char)(i + 7);
		s2[i] = (char)(i + 7);
	}
	ft_bzero(s1 + 5, 12);
	bzero(s2 + 5, 12);
	check_mem("ft_bzero", s1, s2, 32);
}

static void test_memcpy_memmove_memchr_memcmp(void)
{
	char src1[] = "abcdefghij";
	char dst1[32];
	char ref1[32];
	char src2[] = "abcdef";
	char dst2[] = "zzzzzz";
	char mem[] = "abcdeffghij";
	char *p;
	char overlap_src[] = "0123456789";
	char overlap_dst[20];
	char overlap_ref[20];

	memcpy(ref1, src1, sizeof(src1));
	ft_memcpy(dst1, src1, sizeof(src1));
	check_mem("ft_memcpy full", dst1, ref1, sizeof(src1));

	memcpy(dst2, src2, 6);
	ft_memcpy(dst2, src2, 6);
	check_mem("ft_memcpy small", dst2, src2, 6);

	memcpy(overlap_ref, overlap_src, sizeof(overlap_src));
	memcpy(overlap_dst, overlap_src, sizeof(overlap_src));
	memmove(overlap_dst, overlap_dst + 2, 5);
	memcpy(overlap_ref, overlap_src, sizeof(overlap_src));
	ft_memmove(overlap_ref, overlap_ref + 2, 5);
	check_mem("ft_memmove overlap mid", overlap_ref, overlap_dst, sizeof(overlap_src));

	p = memchr(mem, 'f', 10);
	check_ptr("ft_memchr found", ft_memchr(mem, 'f', 10), p);
	check_ptr("ft_memchr absent", ft_memchr(mem, 'z', 10), memchr(mem, 'z', 10));
	check_int("ft_memcmp same", ft_memcmp("abcd", "abcd", 4), memcmp("abcd", "abcd", 4));
	check_int("ft_memcmp diff", ft_memcmp("abcx", "abcy", 4), memcmp("abcx", "abcy", 4));
	check_int("ft_memcmp shorter", ft_memcmp("abcdef", "abc", 3), memcmp("abcdef", "abc", 3));
	check_int("ft_memcmp zero", ft_memcmp("abc", "abc", 0), memcmp("abc", "abc", 0));
}

static void test_strchr_strrchr_strdup_strnstr(void)
{
	char haystack[] = "hello world hello";
	char empty[] = "";
	char *p_ref;
	char *p_ft;
	char *dup_ref;
	char *dup_ft;

	p_ref = strchr(haystack, 'w');
	p_ft = ft_strchr(haystack, 'w');
	check_ptr("ft_strchr found", p_ft, p_ref);
	check_ptr("ft_strchr absent", ft_strchr(haystack, 'z'), strchr(haystack, 'z'));
	check_ptr("ft_strchr empty", ft_strchr(empty, 'x'), strchr(empty, 'x'));

	p_ref = strrchr(haystack, 'o');
	p_ft = ft_strrchr(haystack, 'o');
	check_ptr("ft_strrchr found", p_ft, p_ref);
	check_ptr("ft_strrchr absent", ft_strrchr(haystack, 'z'), strrchr(haystack, 'z'));
	check_ptr("ft_strrchr empty", ft_strrchr(empty, 'x'), strrchr(empty, 'x'));

	dup_ref = strdup("libft");
	dup_ft = ft_strdup("libft");
	check_str("ft_strdup", dup_ft, dup_ref);
	free(dup_ref);
	free(dup_ft);

	p_ref = ref_strnstr("mississippi", "issip", 9);
	p_ft = ft_strnstr("mississippi", "issip", 9);
	check_ptr("ft_strnstr found", p_ft, p_ref);
	check_ptr("ft_strnstr absent", ft_strnstr("abcde", "xyz", 5), ref_strnstr("abcde", "xyz", 5));
	check_ptr("ft_strnstr empty needle", ft_strnstr("abcd", "", 4), ref_strnstr("abcd", "", 4));
	check_ptr("ft_strnstr over len", ft_strnstr("abcd", "bc", 2), ref_strnstr("abcd", "bc", 2));
}

static void test_calloc(void)
{
	char *a = ft_calloc(5, sizeof(int));
	char *b = calloc(5, sizeof(int));
	int i;

	if (!a || !b)
	{
		printf("FAIL: ft_calloc/calloc returned NULL on valid allocation\n");
		g_failures++;
		return;
	}
	for (i = 0; i < 5 * (int)sizeof(int); i++)
		check_bool("ft_calloc zeroed", a[i] == 0, b[i] == 0);
	free(b);
	free(a);
}

static void test_strlcpy_strlcat(void)
{
	char dst1[16];
	char dst2[16];
	char src[] = "hello";
	char left[] = "abc";
	char right[] = "xyz";
	size_t ref_len;
	size_t ft_len;
	char ref_buf[16];

	memset(dst1, 'X', sizeof(dst1));
	memset(dst2, 'X', sizeof(dst2));
	ref_len = ref_strlcpy(dst2, src, 6);
	ft_len = ft_strlcpy(dst1, src, 6);
	check_size_t_case("ft_strlcpy len", src, ft_len, ref_len);
	check_str_case("ft_strlcpy content", src, dst1, dst2);

	memset(dst1, 0, sizeof(dst1));
	memset(dst2, 0, sizeof(dst2));
	strcpy(dst1, left);
	strcpy(dst2, left);
	ft_len = ft_strlcat(dst1, right, 6);
	ref_len = ref_strlcat(dst2, right, 6);
	check_size_t_case("ft_strlcat return", left, ft_len, ref_len);
	check_str_case("ft_strlcat final", right, dst1, dst2);

	memset(dst1, 0, sizeof(dst1));
	memset(dst2, 0, sizeof(dst2));
	strcpy(dst1, "0123456789");
	strcpy(dst2, "0123456789");
	ft_strlcat(dst1, "ABC", 5);
	ref_strlcat(dst2, "ABC", 5);
	check_str_case("ft_strlcat truncation", "ABC", dst1, dst2);

	memset(ref_buf, 'A', sizeof(ref_buf));
	ref_buf[0] = '\0';
	ft_strlcpy(ref_buf, "test", 4);
	check_str_case("ft_strlcpy empty buffer", "test", ref_buf, "tes");
}

int main(void)
{
	test_ctypes();
	test_atoi();
	test_strlen_strncmp();
	test_memset_bzero();
	test_memcpy_memmove_memchr_memcmp();
	test_strchr_strrchr_strdup_strnstr();
	test_calloc();
	test_strlcpy_strlcat();

	if (g_failures == 0)
	{
		printf("All libft tests passed against libc behavior.\n");
		return (0);
	}
	printf("Total failures: %d\n", g_failures);
	return (1);
}