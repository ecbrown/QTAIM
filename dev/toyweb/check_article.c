/*
 * check_article.c -- the toy page's article against the site's rules, for check.sh. Reads one file and checks:
 *   1. wrapped in one root element, it is well-formed XML with namespaces. libexpat reads it as Python's ElementTree
 *      does (the same library, UTF-8, "}" as the separator of a namespace and a name), so that the two give the same
 *      verdict on every input, which a parser written here would not do for the whole of XML;
 *   2. it holds no exclamation mark, no "mathvariant", and no backtick outside <code>...</code>;
 *   3. every fill="..." and stroke="..." (so spelled, with double quotes and no space around the equals sign: the
 *      Python looked for those spellings only) is "#rrggbb" or "none".
 *
 * Usage: check_article <article.html>. Exit status 0 when all of it holds; otherwise 1, with the reasons on standard
 * error. Needs libexpat and its header, which the compiler finds on its own paths: cc -std=c17 check_article.c -lexpat.
 * Elsewhere, check.sh and test_check_tools.sh take EXPAT_CFLAGS and EXPAT_LIBS (see README.md). This is a development
 * tool: nothing in the library build uses libexpat.
 * SPDX-License-Identifier: MIT
 */
#include <expat.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PREFIX "<root>"
#define SUFFIX "</root>"
#define CHUNK 65536

/* Expat 2.9 added the 64-bit position functions and deprecated the others, which are the only ones in older versions.
 */
#if XML_MAJOR_VERSION > 2 || (XML_MAJOR_VERSION == 2 && XML_MINOR_VERSION >= 9)
#define CURRENT_LINE(parser) XML_GetCurrentLineNumber64(parser)
#define CURRENT_COLUMN(parser) XML_GetCurrentColumnNumber64(parser)
#else
#define CURRENT_LINE(parser) XML_GetCurrentLineNumber(parser)
#define CURRENT_COLUMN(parser) XML_GetCurrentColumnNumber(parser)
#endif

static int has_at(const unsigned char *s, size_t n, size_t i, const char *text)
{
    size_t len = strlen(text);
    return i <= n && len <= n - i && memcmp(s + i, text, len) == 0;
}

/* The count of the occurrences of text, not overlapping, as str.count does. */
static size_t count_text(const unsigned char *s, size_t n, const char *text)
{
    size_t count = 0, len = strlen(text);
    for (size_t i = 0; i <= n && len <= n - i;)
        if (memcmp(s + i, text, len) == 0) {
            ++count;
            i += len;
        } else
            ++i;
    return count;
}

/* The count of backticks left once each <code>, up to the next </code>, is taken out (the first closing tag, across
 * lines). */
static size_t backticks_outside_code(const unsigned char *s, size_t n)
{
    size_t count = 0;
    for (size_t i = 0; i < n;) {
        if (has_at(s, n, i, "<code>")) {
            size_t q = i + 6;
            while (q < n && !has_at(s, n, q, "</code>")) ++q;
            if (q < n) {
                i = q + 7;
                continue;
            }
        }
        if (s[i] == '`') ++count;
        ++i;
    }
    return count;
}

static int color_ok(const unsigned char *v, size_t len)
{
    if (len == 4 && memcmp(v, "none", 4) == 0) return 1;
    if (len != 7 || v[0] != '#') return 0;
    for (size_t i = 1; i < 7; ++i)
        if (!((v[i] >= '0' && v[i] <= '9') || (v[i] >= 'a' && v[i] <= 'f') || (v[i] >= 'A' && v[i] <= 'F'))) return 0;
    return 1;
}

/* Appends one reason, the text and then up to len bytes of a value, to the list in buf; a list too long is cut short.
 */
static void add_reason(char *buf, size_t size, size_t *used, const char *text, const unsigned char *value, size_t len)
{
    size_t room = *used < size ? size - *used : 0;
    const char *shown = value ? (const char *)value : "";
    int w;
    if (len > 200) len = 200;
    w = snprintf(buf + *used, room, "%s%s%.*s", *used ? "; " : "", text, (int)len, shown);
    if (w > 0) *used += (size_t)w;
    if (*used >= size) *used = size - 1;
}

/* Parses PREFIX, the article and SUFFIX as one document, in pieces that an int can count. */
static int check_xml(const unsigned char *article, size_t n)
{
    XML_Parser parser = XML_ParserCreateNS("UTF-8", '}');
    size_t used = 0;
    int ok;
    if (!parser) {
        fprintf(stderr, "   out of memory\n");
        return 0;
    }
    ok = XML_Parse(parser, PREFIX, (int)(sizeof PREFIX - 1), XML_FALSE) == XML_STATUS_OK;
    while (ok && used < n) {
        size_t chunk = n - used < CHUNK ? n - used : CHUNK;
        ok = XML_Parse(parser, (const char *)article + used, (int)chunk, XML_FALSE) == XML_STATUS_OK;
        used += chunk;
    }
    if (ok) ok = XML_Parse(parser, SUFFIX, (int)(sizeof SUFFIX - 1), XML_TRUE) == XML_STATUS_OK;
    if (!ok) {
        unsigned long long line = CURRENT_LINE(parser), column = CURRENT_COLUMN(parser) + 1ULL;
        if (line == 1 && column > sizeof PREFIX - 1)
            column -= sizeof PREFIX - 1; /* PREFIX is not part of the article */
        fprintf(stderr, "   the article does not parse as XML: %s, at line %llu, column %llu\n",
                XML_ErrorString(XML_GetErrorCode(parser)), line, column);
    }
    XML_ParserFree(parser);
    return ok;
}

int main(int argc, char **argv)
{
    FILE *f;
    unsigned char *article;
    size_t n = 0, cap = 1 << 16, problems = 0;
    char reasons[4096] = "";

    if (argc != 2) {
        fprintf(stderr, "usage: %s <article.html>\n", argv[0]);
        return 2;
    }
    f = fopen(argv[1], "rb");
    if (!f) {
        fprintf(stderr, "   cannot read %s\n", argv[1]);
        return 1;
    }
    article = malloc(cap);
    while (article) {
        unsigned char *grown;
        n += fread(article + n, 1, cap - n, f);
        if (n < cap) break;
        if (cap > SIZE_MAX / 2) {
            free(article);
            article = NULL;
            break;
        }
        cap *= 2;
        grown = realloc(article, cap);
        if (!grown) {
            free(article);
            article = NULL;
        } else
            article = grown;
    }
    if (ferror(f)) {
        fprintf(stderr, "   cannot read %s\n", argv[1]);
        fclose(f);
        free(article);
        return 1;
    }
    fclose(f);
    if (!article) {
        fprintf(stderr, "   out of memory, or an article too large\n");
        return 1;
    }

    if (!check_xml(article, n)) ++problems;

    {
        size_t exclamations = count_text(article, n, "!"), variants = count_text(article, n, "mathvariant");
        size_t backticks = backticks_outside_code(article, n);
        size_t used = 0;
        const char *words[3] = {"an exclamation mark", "mathvariant", "a backtick outside code"};
        size_t counts[3] = {exclamations, variants, backticks};
        for (int k = 0; k < 3; ++k)
            if (counts[k]) add_reason(reasons, sizeof reasons, &used, words[k], NULL, 0);
        for (size_t i = 0; i < n;) { /* fill="..." and stroke="...", anywhere, one after another */
            const char *key = has_at(article, n, i, "fill=\"")     ? "fill=\""
                              : has_at(article, n, i, "stroke=\"") ? "stroke=\""
                                                                   : NULL;
            size_t v, q;
            if (!key) {
                ++i;
                continue;
            }
            v = i + strlen(key);
            for (q = v; q < n && article[q] != '"'; ++q) {
            }
            if (q >= n) {
                ++i;
                continue;
            }
            if (!color_ok(article + v, q - v))
                add_reason(reasons, sizeof reasons, &used, "a color other than #rrggbb: ", article + v, q - v);
            i = q + 1;
        }
        if (used) {
            fprintf(stderr, "   the article has %s\n", reasons);
            ++problems;
        }
    }
    free(article);
    if (problems) return 1;
    printf("   parses as XML; no exclamation marks, mathvariant or stray backticks; fill and stroke colors #rrggbb or "
           "none\n");
    return 0;
}
