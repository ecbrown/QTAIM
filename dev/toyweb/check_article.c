/*
 * check_article.c -- the toy page's article against the site's rules, for check.sh. Reads one file and checks:
 *   1. wrapped in one root element, it is well-formed XML with namespaces, as Python's ElementTree reads it: tags nest
 *      and match, attribute values are quoted and not repeated, only the five predefined entities and numeric
 *      character references occur, every character is one that XML allows, and every namespace prefix is declared;
 *   2. it holds no exclamation mark, no "mathvariant", and no backtick outside <code>...</code>;
 *   3. every fill and stroke attribute is "#rrggbb" or "none".
 *
 * Usage: check_article <article.html>. Exit status 0 when all of it holds; otherwise 1, with the reasons on standard
 * error.
 * SPDX-License-Identifier: MIT
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ATTRIBUTES 256
#define PREFIX "<root>"
#define SUFFIX "</root>"

typedef struct {
    size_t name, name_len, value, value_len;
} attribute;

typedef struct {
    size_t prefix, prefix_len, uri, uri_len;
} binding;

typedef struct {
    size_t name, name_len, mark;
} element;

typedef struct {
    const unsigned char *s; /* the document: PREFIX, the article, SUFFIX */
    size_t n, p;            /* its length, and the read position */
    const char *error;      /* the first error found, or NULL */
    size_t error_at;
    binding *bound; /* the namespace declarations in scope, innermost last */
    size_t n_bound, cap_bound;
    element *open; /* the open elements, innermost last */
    size_t n_open, cap_open;
} parser;

static int is_space(unsigned char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r'; }

static int legal_char(unsigned long c)
{
    return c == 0x9 || c == 0xA || c == 0xD || (c >= 0x20 && c <= 0xD7FF) || (c >= 0xE000 && c <= 0xFFFD) ||
           (c >= 0x10000 && c <= 0x10FFFF);
}

/* The characters of a name, as in XML 1.0, fifth edition. */
static int name_start(unsigned long c)
{
    return c == ':' || c == '_' || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= 0xC0 && c <= 0xD6) ||
           (c >= 0xD8 && c <= 0xF6) || (c >= 0xF8 && c <= 0x2FF) || (c >= 0x370 && c <= 0x37D) ||
           (c >= 0x37F && c <= 0x1FFF) || (c >= 0x200C && c <= 0x200D) || (c >= 0x2070 && c <= 0x218F) ||
           (c >= 0x2C00 && c <= 0x2FEF) || (c >= 0x3001 && c <= 0xD7FF) || (c >= 0xF900 && c <= 0xFDCF) ||
           (c >= 0xFDF0 && c <= 0xFFFD) || (c >= 0x10000 && c <= 0xEFFFF);
}

static int name_char(unsigned long c)
{
    return name_start(c) || c == '-' || c == '.' || (c >= '0' && c <= '9') || c == 0xB7 || (c >= 0x300 && c <= 0x36F) ||
           (c >= 0x203F && c <= 0x2040);
}

/* Decodes the character at s[p], which is valid UTF-8 (the whole input was checked first). */
static unsigned long decode(const unsigned char *s, size_t p, size_t *len)
{
    unsigned char c = s[p];
    if (c < 0x80) {
        *len = 1;
        return c;
    }
    if (c < 0xE0) {
        *len = 2;
        return ((unsigned long)(c & 0x1F) << 6) | (s[p + 1] & 0x3F);
    }
    if (c < 0xF0) {
        *len = 3;
        return ((unsigned long)(c & 0x0F) << 12) | ((unsigned long)(s[p + 1] & 0x3F) << 6) | (s[p + 2] & 0x3F);
    }
    *len = 4;
    return ((unsigned long)(c & 0x07) << 18) | ((unsigned long)(s[p + 1] & 0x3F) << 12) |
           ((unsigned long)(s[p + 2] & 0x3F) << 6) | (s[p + 3] & 0x3F);
}

/* Checks that the bytes are UTF-8 and every character is one that XML allows; on a failure, where it is. */
static int check_characters(const unsigned char *s, size_t n, size_t *at)
{
    size_t i = 0;
    while (i < n) {
        unsigned char c = s[i];
        size_t len = c < 0x80                 ? 1
                     : c >= 0xC2 && c <= 0xDF ? 2
                     : c >= 0xE0 && c <= 0xEF ? 3
                     : c >= 0xF0 && c <= 0xF4 ? 4
                                              : 0;
        unsigned long cp;
        if (len == 0 || i + len > n) {
            *at = i;
            return 0;
        }
        for (size_t k = 1; k < len; ++k)
            if ((s[i + k] & 0xC0) != 0x80) {
                *at = i;
                return 0;
            }
        cp = decode(s, i, &len);
        if ((len == 3 && cp < 0x800) || (len == 4 && (cp < 0x10000 || cp > 0x10FFFF)) ||
            (cp >= 0xD800 && cp <= 0xDFFF) || !legal_char(cp)) {
            *at = i;
            return 0;
        }
        i += len;
    }
    return 1;
}

static int fail(parser *ps, const char *what, size_t at)
{
    if (!ps->error) {
        ps->error = what;
        ps->error_at = at;
    }
    return 0;
}

static int starts_with(const parser *ps, const char *text)
{
    size_t len = strlen(text);
    return ps->p + len <= ps->n && memcmp(ps->s + ps->p, text, len) == 0;
}

static size_t skip_space(parser *ps)
{
    size_t from = ps->p;
    while (ps->p < ps->n && is_space(ps->s[ps->p])) ++ps->p;
    return ps->p - from;
}

static int read_name(parser *ps, size_t *start, size_t *len)
{
    size_t q = ps->p, l;
    unsigned long c;
    if (q >= ps->n) return 0;
    c = decode(ps->s, q, &l);
    if (!name_start(c)) return 0;
    q += l;
    while (q < ps->n) {
        c = decode(ps->s, q, &l);
        if (!name_char(c)) break;
        q += l;
    }
    *start = ps->p;
    *len = q - ps->p;
    ps->p = q;
    return 1;
}

/* At '&': a numeric character reference to a character XML allows, or one of the five predefined entities. */
static int reference(parser *ps)
{
    static const char *const names[] = {"amp;", "lt;", "gt;", "quot;", "apos;"};
    size_t q = ps->p + 1;
    if (q < ps->n && ps->s[q] == '#') {
        unsigned long v = 0;
        int digits = 0, hex = 0;
        ++q;
        if (q < ps->n && ps->s[q] == 'x') {
            hex = 1;
            ++q;
        }
        while (q < ps->n) {
            unsigned char c = ps->s[q];
            unsigned d;
            if (c >= '0' && c <= '9')
                d = c - '0';
            else if (hex && c >= 'a' && c <= 'f')
                d = c - 'a' + 10;
            else if (hex && c >= 'A' && c <= 'F')
                d = c - 'A' + 10;
            else
                break;
            v = v * (hex ? 16 : 10) + d;
            if (v > 0x10FFFF) return fail(ps, "a character reference to no character", ps->p);
            ++digits;
            ++q;
        }
        if (!digits || q >= ps->n || ps->s[q] != ';') return fail(ps, "a malformed character reference", ps->p);
        if (!legal_char(v)) return fail(ps, "a character reference to a character XML does not allow", ps->p);
        ps->p = q + 1;
        return 1;
    }
    for (size_t k = 0; k < sizeof names / sizeof *names; ++k) {
        size_t len = strlen(names[k]);
        if (q + len <= ps->n && memcmp(ps->s + q, names[k], len) == 0) {
            ps->p = q + len;
            return 1;
        }
    }
    return fail(ps, "an '&' that starts no predefined entity or character reference", ps->p);
}

/* Splits a name at its colon: a name has at most one, and neither part is empty or starts with a non-letter. */
static int split_name(const parser *ps, size_t start, size_t len, size_t *prefix_len)
{
    const unsigned char *name = ps->s + start;
    const unsigned char *colon = memchr(name, ':', len);
    size_t l;
    *prefix_len = 0;
    if (!colon) return 1;
    *prefix_len = (size_t)(colon - name);
    if (*prefix_len == 0 || *prefix_len + 1 >= len || memchr(colon + 1, ':', len - *prefix_len - 1)) return 0;
    return name_start(decode(ps->s, start + *prefix_len + 1, &l));
}

static int same(const parser *ps, size_t a, size_t alen, const char *text)
{
    return alen == strlen(text) && memcmp(ps->s + a, text, alen) == 0;
}

static int in_scope(const parser *ps, size_t prefix, size_t prefix_len, size_t *uri, size_t *uri_len)
{
    if (same(ps, prefix, prefix_len, "xml")) {
        *uri = 0;
        *uri_len = 0;
        return 1;
    }
    for (size_t k = ps->n_bound; k-- > 0;) {
        const binding *b = &ps->bound[k];
        if (b->prefix_len == prefix_len && memcmp(ps->s + b->prefix, ps->s + prefix, prefix_len) == 0) {
            *uri = b->uri;
            *uri_len = b->uri_len;
            return 1;
        }
    }
    return 0;
}

static int bind(parser *ps, size_t prefix, size_t prefix_len, size_t uri, size_t uri_len)
{
    if (ps->n_bound == ps->cap_bound) {
        size_t cap = ps->cap_bound ? 2 * ps->cap_bound : 64;
        binding *grown = realloc(ps->bound, cap * sizeof *grown);
        if (!grown) return fail(ps, "out of memory", ps->p);
        ps->bound = grown;
        ps->cap_bound = cap;
    }
    ps->bound[ps->n_bound++] = (binding){prefix, prefix_len, uri, uri_len};
    return 1;
}

static int push_open(parser *ps, size_t name, size_t name_len, size_t mark)
{
    if (ps->n_open == ps->cap_open) {
        size_t cap = ps->cap_open ? 2 * ps->cap_open : 64;
        element *grown = realloc(ps->open, cap * sizeof *grown);
        if (!grown) return fail(ps, "out of memory", ps->p);
        ps->open = grown;
        ps->cap_open = cap;
    }
    ps->open[ps->n_open++] = (element){name, name_len, mark};
    return 1;
}

static int start_tag(parser *ps)
{
    static const char xml_uri[] = "http://www.w3.org/XML/1998/namespace", xmlns_uri[] = "http://www.w3.org/2000/xmlns/";
    attribute attrs[MAX_ATTRIBUTES];
    size_t n_attrs = 0, name, name_len, mark = ps->n_bound, tag_at = ps->p, prefix_len, uri, uri_len;
    int empty = 0;
    ++ps->p;
    if (!read_name(ps, &name, &name_len)) return fail(ps, "a '<' that starts no tag", tag_at);
    for (;;) {
        size_t spaces = skip_space(ps), a, alen, v;
        unsigned char quote;
        if (ps->p >= ps->n) return fail(ps, "the input ends inside a tag", tag_at);
        if (ps->s[ps->p] == '>') {
            ++ps->p;
            break;
        }
        if (ps->s[ps->p] == '/') {
            if (ps->p + 1 < ps->n && ps->s[ps->p + 1] == '>') {
                ps->p += 2;
                empty = 1;
                break;
            }
            return fail(ps, "a '/' inside a tag", ps->p);
        }
        if (!spaces) return fail(ps, "no space before an attribute", ps->p);
        if (!read_name(ps, &a, &alen)) return fail(ps, "a malformed attribute name", ps->p);
        skip_space(ps);
        if (ps->p >= ps->n || ps->s[ps->p] != '=') return fail(ps, "an attribute without '='", ps->p);
        ++ps->p;
        skip_space(ps);
        if (ps->p >= ps->n || (ps->s[ps->p] != '"' && ps->s[ps->p] != '\''))
            return fail(ps, "an unquoted attribute value", ps->p);
        quote = ps->s[ps->p++];
        v = ps->p;
        while (ps->p < ps->n && ps->s[ps->p] != quote) {
            if (ps->s[ps->p] == '<') return fail(ps, "a '<' in an attribute value", ps->p);
            if (ps->s[ps->p] == '&') {
                if (!reference(ps)) return 0;
            } else
                ++ps->p;
        }
        if (ps->p >= ps->n) return fail(ps, "an attribute value that does not end", v);
        if (n_attrs == MAX_ATTRIBUTES) return fail(ps, "too many attributes", tag_at);
        attrs[n_attrs++] = (attribute){a, alen, v, ps->p - v};
        ++ps->p;
    }
    for (size_t i = 0; i < n_attrs; ++i)
        for (size_t j = i + 1; j < n_attrs; ++j)
            if (attrs[i].name_len == attrs[j].name_len &&
                memcmp(ps->s + attrs[i].name, ps->s + attrs[j].name, attrs[i].name_len) == 0)
                return fail(ps, "an attribute given twice", attrs[j].name);
    /* the namespace declarations of this tag come into scope first */
    for (size_t i = 0; i < n_attrs; ++i) {
        const attribute *at = &attrs[i];
        if (same(ps, at->name, at->name_len, "xmlns")) {
            if (!bind(ps, at->name, 0, at->value, at->value_len)) return 0;
        } else if (at->name_len > 6 && memcmp(ps->s + at->name, "xmlns:", 6) == 0) {
            size_t pre = at->name + 6, pre_len = at->name_len - 6;
            if (!split_name(ps, at->name, at->name_len, &prefix_len) || prefix_len != 5)
                return fail(ps, "a malformed namespace declaration", at->name);
            if (at->value_len == 0) return fail(ps, "a prefix declared as empty", at->name);
            if (same(ps, pre, pre_len, "xmlns")) return fail(ps, "the prefix xmlns declared", at->name);
            if (same(ps, pre, pre_len, "xml") !=
                (at->value_len == sizeof xml_uri - 1 && memcmp(ps->s + at->value, xml_uri, at->value_len) == 0))
                return fail(ps, "the prefix xml and its namespace not kept together", at->name);
            if (at->value_len == sizeof xmlns_uri - 1 && memcmp(ps->s + at->value, xmlns_uri, at->value_len) == 0)
                return fail(ps, "the namespace of xmlns declared", at->name);
            if (!bind(ps, pre, pre_len, at->value, at->value_len)) return 0;
        }
    }
    if (!split_name(ps, name, name_len, &prefix_len)) return fail(ps, "a malformed element name", name);
    if (prefix_len && (same(ps, name, prefix_len, "xmlns") || !in_scope(ps, name, prefix_len, &uri, &uri_len)))
        return fail(ps, "an element with a prefix that is not declared", name);
    for (size_t i = 0; i < n_attrs; ++i) {
        const attribute *at = &attrs[i];
        size_t ai_uri, ai_uri_len;
        if (same(ps, at->name, at->name_len, "xmlns") ||
            (at->name_len > 6 && memcmp(ps->s + at->name, "xmlns:", 6) == 0))
            continue;
        if (!split_name(ps, at->name, at->name_len, &prefix_len))
            return fail(ps, "a malformed attribute name", at->name);
        if (!prefix_len) continue;
        if (!in_scope(ps, at->name, prefix_len, &ai_uri, &ai_uri_len))
            return fail(ps, "an attribute with a prefix that is not declared", at->name);
        for (size_t j = i + 1; j < n_attrs; ++j) { /* the same name in the same namespace under two prefixes */
            const attribute *bt = &attrs[j];
            size_t bp, bj_uri, bj_uri_len;
            if (!split_name(ps, bt->name, bt->name_len, &bp) || !bp ||
                !in_scope(ps, bt->name, bp, &bj_uri, &bj_uri_len))
                continue;
            if (bt->name_len - bp == at->name_len - prefix_len && bj_uri_len == ai_uri_len &&
                memcmp(ps->s + bt->name + bp, ps->s + at->name + prefix_len, bt->name_len - bp) == 0 &&
                memcmp(ps->s + bj_uri, ps->s + ai_uri, ai_uri_len) == 0)
                return fail(ps, "an attribute given twice under two prefixes of one namespace", bt->name);
        }
    }
    if (empty) {
        ps->n_bound = mark;
        return 1;
    }
    return push_open(ps, name, name_len, mark);
}

static int end_tag(parser *ps)
{
    size_t name, name_len, at = ps->p;
    const element *top = &ps->open[ps->n_open - 1];
    ps->p += 2;
    if (!read_name(ps, &name, &name_len)) return fail(ps, "a malformed end tag", at);
    skip_space(ps);
    if (ps->p >= ps->n || ps->s[ps->p] != '>') return fail(ps, "an end tag that does not end", at);
    ++ps->p;
    if (name_len != top->name_len || memcmp(ps->s + name, ps->s + top->name, name_len) != 0)
        return fail(ps, "an end tag that does not match its start tag", at);
    ps->n_bound = top->mark;
    --ps->n_open;
    return 1;
}

static int comment(parser *ps)
{
    size_t at = ps->p;
    for (size_t q = ps->p + 4; q + 1 < ps->n; ++q)
        if (ps->s[q] == '-' && ps->s[q + 1] == '-') {
            if (q + 2 < ps->n && ps->s[q + 2] == '>') {
                ps->p = q + 3;
                return 1;
            }
            return fail(ps, "'--' inside a comment", q);
        }
    return fail(ps, "a comment that does not end", at);
}

static int instruction(parser *ps)
{
    size_t at = ps->p, target, target_len;
    ps->p += 2;
    if (!read_name(ps, &target, &target_len)) return fail(ps, "a processing instruction without a target", at);
    if (target_len == 3 && (ps->s[target] | 0x20) == 'x' && (ps->s[target + 1] | 0x20) == 'm' &&
        (ps->s[target + 2] | 0x20) == 'l')
        return fail(ps, "an XML declaration inside the document", at);
    if (!starts_with(ps, "?>") && (ps->p >= ps->n || !is_space(ps->s[ps->p])))
        return fail(ps, "a malformed processing instruction", at);
    for (size_t q = ps->p; q + 1 < ps->n; ++q)
        if (ps->s[q] == '?' && ps->s[q + 1] == '>') {
            ps->p = q + 2;
            return 1;
        }
    return fail(ps, "a processing instruction that does not end", at);
}

static int cdata(parser *ps)
{
    size_t at = ps->p;
    for (size_t q = ps->p + 9; q + 2 < ps->n; ++q)
        if (ps->s[q] == ']' && ps->s[q + 1] == ']' && ps->s[q + 2] == '>') {
            ps->p = q + 3;
            return 1;
        }
    return fail(ps, "a CDATA section that does not end", at);
}

/* The document: one element, then comments, instructions and white space. */
static int document(parser *ps)
{
    if (!starts_with(ps, "<") || !start_tag(ps)) return fail(ps, "no root element", 0);
    while (ps->n_open) {
        if (ps->p >= ps->n) return fail(ps, "the input ends inside an element", ps->p);
        if (ps->s[ps->p] == '&') {
            if (!reference(ps)) return 0;
        } else if (ps->s[ps->p] != '<') {
            if (ps->s[ps->p] == ']' && starts_with(ps, "]]>")) return fail(ps, "']]>' in text", ps->p);
            ++ps->p;
        } else if (starts_with(ps, "</")) {
            if (!end_tag(ps)) return 0;
        } else if (starts_with(ps, "<!--")) {
            if (!comment(ps)) return 0;
        } else if (starts_with(ps, "<![CDATA[")) {
            if (!cdata(ps)) return 0;
        } else if (starts_with(ps, "<?")) {
            if (!instruction(ps)) return 0;
        } else if (starts_with(ps, "<!"))
            return fail(ps, "markup that is not a comment or a CDATA section", ps->p);
        else if (!start_tag(ps))
            return 0;
    }
    while (ps->p < ps->n) {
        if (is_space(ps->s[ps->p]))
            ++ps->p;
        else if (starts_with(ps, "<!--")) {
            if (!comment(ps)) return 0;
        } else if (starts_with(ps, "<?")) {
            if (!instruction(ps)) return 0;
        } else
            return fail(ps, "content after the end of the root element", ps->p);
    }
    return 1;
}

/* The line and column of a byte of the article (the document begins with PREFIX, which is not part of it). */
static void where(const unsigned char *article, size_t n, size_t at, size_t *line, size_t *column)
{
    size_t last = 0;
    *line = 1;
    if (at > n) at = n;
    for (size_t i = 0; i < at; ++i)
        if (article[i] == '\n') {
            ++*line;
            last = i + 1;
        }
    *column = at - last + 1;
}

static int has_at(const unsigned char *s, size_t n, size_t i, const char *text)
{
    size_t len = strlen(text);
    return i + len <= n && memcmp(s + i, text, len) == 0;
}

/* The count of the occurrences of text, not overlapping, as str.count does. */
static size_t count_text(const unsigned char *s, size_t n, const char *text)
{
    size_t count = 0, len = strlen(text);
    for (size_t i = 0; i + len <= n;)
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

int main(int argc, char **argv)
{
    FILE *f;
    unsigned char *article, *doc;
    size_t n = 0, cap = 1 << 16, at, line, column, problems = 0;
    parser ps;
    int ok;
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
        size_t got = fread(article + n, 1, cap - n, f);
        n += got;
        if (n < cap) break;
        cap *= 2;
        unsigned char *grown = realloc(article, cap);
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
        fprintf(stderr, "   out of memory\n");
        return 1;
    }

    if (!check_characters(article, n, &at)) {
        where(article, n, at, &line, &column);
        fprintf(stderr,
                "   the article has bytes that are not UTF-8 or a character that XML does not allow, at line %zu, "
                "column %zu\n",
                line, column);
        free(article);
        return 1;
    }
    doc = malloc(strlen(PREFIX) + n + strlen(SUFFIX) + 1);
    if (!doc) {
        fprintf(stderr, "   out of memory\n");
        free(article);
        return 1;
    }
    memcpy(doc, PREFIX, strlen(PREFIX));
    memcpy(doc + strlen(PREFIX), article, n);
    memcpy(doc + strlen(PREFIX) + n, SUFFIX, strlen(SUFFIX));
    memset(&ps, 0, sizeof ps);
    ps.s = doc;
    ps.n = strlen(PREFIX) + n + strlen(SUFFIX);
    ok = document(&ps);
    if (!ok) {
        where(article, n, ps.error_at < strlen(PREFIX) ? 0 : ps.error_at - strlen(PREFIX), &line, &column);
        fprintf(stderr, "   the article does not parse as XML: %s, at line %zu, column %zu\n",
                ps.error ? ps.error : "an error", line, column);
        ++problems;
    }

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
    free(ps.bound);
    free(ps.open);
    free(doc);
    free(article);
    if (problems) return 1;
    printf("   parses as XML; no exclamation marks, mathvariant or stray backticks; colors #rrggbb\n");
    return 0;
}
