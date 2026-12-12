/*
 * check_report.c -- the page's agreement report, for check.sh. The page asks the local server that serves it for
 * "selftest-report?" followed by its result as URL-encoded JSON, and the server logs the request. This finds the
 * request in the log, writes the result as JSON with the browser's name added, prints its figures and the page's own
 * verdict, and exits with 1 unless that verdict is pass and the report is whole.
 *
 * The page writes true and false for its flags and, for each entry of the table of the math library, a name and three
 * numbers. Its other numbers are numbers too, except that JSON has no infinity: a run in which a relative or an
 * absolute difference is infinite (a scale of 0 and values that differ) writes null for it. This program reads that
 * null as infinity, saves the report and prints "inf"; a report that passes with an infinite difference contradicts
 * itself, and is rejected. So is a report with a field of another kind, with a message: the Python that this program
 * replaced let some such reports through by accident of its duck typing (a number taken as a verdict, even the string
 * "false" taken as one, an entry of the table never looked at when its count was 0). Where the Python took the last of
 * two members of one name, so does this program. Nothing is made up: a field that cannot be read, an allocation or a
 * write that fails, and a console log that cannot be read all end the check with 1.
 *
 * Maintainer, 2026-12-12: the port keeps the same checks on the same inputs; a failed report is rejected.
 *
 * Usage: check_report <server log> <result JSON to write> <browser console log> <browser version text>
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEPTH 64
#define CONSOLE_LINES 20
#define CONSOLE_COLUMNS 300

typedef enum { J_NULL, J_FALSE, J_TRUE, J_NUMBER, J_STRING, J_ARRAY, J_OBJECT } jtype;

typedef struct {
    jtype type;
    size_t start, end;  /* the text of the value: bytes start to end of the JSON text */
    size_t first, next; /* its first member or element, and its next sibling: indices into the pool, 0 for none */
    size_t key_start, key_end; /* of a member of an object: the text of its key, quotes included */
} jnode;

typedef struct {
    const char *text; /* the JSON text, with a terminator after its n bytes (it may hold a NUL byte before) */
    size_t n, p;
    jnode *nodes; /* the pool; node 0 is unused */
    size_t count, cap;
    const char *error;
    size_t error_at;
    const char *missing; /* the key of the last field asked for that was not there or was of another kind */
} json;

static char *slurp(const char *path, size_t *len)
{
    FILE *f = fopen(path, "rb");
    size_t n = 0, cap = 1 << 16;
    char *buf;
    if (!f) return NULL;
    buf = malloc(cap + 1);
    while (buf) {
        char *grown;
        n += fread(buf + n, 1, cap - n, f);
        if (n < cap) break;
        if (cap > (SIZE_MAX - 1) / 2) {
            free(buf);
            buf = NULL;
            break;
        }
        cap *= 2;
        grown = realloc(buf, cap + 1);
        if (!grown) {
            free(buf);
            buf = NULL;
        } else
            buf = grown;
    }
    if (buf && ferror(f)) {
        free(buf);
        buf = NULL;
    }
    fclose(f);
    if (buf) {
        buf[n] = '\0';
        *len = n;
    }
    return buf;
}

/* ---- JSON: the text, read into a tree of spans of it ---- */

static int bad(json *j, const char *what)
{
    if (!j->error) {
        j->error = what;
        j->error_at = j->p;
    }
    return 0;
}

static size_t add_node(json *j, jtype type, size_t start)
{
    if (j->count == j->cap) {
        size_t cap;
        jnode *grown;
        if (j->cap > SIZE_MAX / 2 / sizeof *grown) return (size_t)bad(j, "the report is too large");
        cap = j->cap < 256 ? 256 : 2 * j->cap; /* the pool starts with one node, so 256 is the first growth */
        grown = realloc(j->nodes, cap * sizeof *grown);
        if (!grown) return (size_t)bad(j, "out of memory");
        j->nodes = grown;
        j->cap = cap;
    }
    j->nodes[j->count] = (jnode){type, start, start, 0, 0, 0, 0};
    return j->count++;
}

static void skip_space(json *j)
{
    while (j->p < j->n &&
           (j->text[j->p] == ' ' || j->text[j->p] == '\t' || j->text[j->p] == '\n' || j->text[j->p] == '\r'))
        ++j->p;
}

static int hex_digit(char c) { return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'); }

static unsigned long hex4(const char *p)
{
    unsigned long v = 0;
    for (int k = 0; k < 4; ++k) v = v * 16 + (unsigned long)(p[k] <= '9' ? p[k] - '0' : (p[k] | 0x20) - 'a' + 10);
    return v;
}

/* At an opening quote: past the closing one. */
static int scan_string(json *j)
{
    ++j->p;
    while (j->p < j->n && j->text[j->p] != '"') {
        unsigned char c = (unsigned char)j->text[j->p];
        if (c < 0x20) return bad(j, "a control character in a string");
        if (c == '\\') {
            if (++j->p >= j->n) break;
            if (j->text[j->p] == 'u') {
                for (size_t k = 1; k <= 4; ++k)
                    if (j->p + k >= j->n || !hex_digit(j->text[j->p + k]))
                        return bad(j, "a bad \\u escape in a string");
                j->p += 4;
            } else if (j->text[j->p] == '\0' || !strchr("\"\\/bfnrt", j->text[j->p])) {
                return bad(j, "a bad escape in a string");
            }
        }
        ++j->p;
    }
    if (j->p >= j->n) return bad(j, "a string that does not end");
    ++j->p;
    return 1;
}

static int scan_digits(json *j)
{
    size_t from = j->p;
    while (j->p < j->n && j->text[j->p] >= '0' && j->text[j->p] <= '9') ++j->p;
    return j->p > from;
}

static size_t parse_value(json *j, size_t depth);

/* At '{' or '[': the object or array, as a node with its members or elements linked as siblings. */
static size_t parse_container(json *j, size_t depth)
{
    char close = j->text[j->p] == '{' ? '}' : ']';
    size_t node = add_node(j, close == '}' ? J_OBJECT : J_ARRAY, j->p), last = 0;
    if (!node) return 0;
    ++j->p;
    skip_space(j);
    if (j->p < j->n && j->text[j->p] == close) {
        ++j->p;
        j->nodes[node].end = j->p;
        return node;
    }
    for (;;) {
        size_t child, key_start = 0, key_end = 0;
        skip_space(j);
        if (close == '}') {
            if (j->p >= j->n || j->text[j->p] != '"') return (size_t)bad(j, "an object member without a key");
            key_start = j->p;
            if (!scan_string(j)) return 0;
            key_end = j->p;
            skip_space(j);
            if (j->p >= j->n || j->text[j->p] != ':') return (size_t)bad(j, "an object member without a ':'");
            ++j->p;
        }
        child = parse_value(j, depth + 1);
        if (!child) return 0;
        j->nodes[child].key_start = key_start;
        j->nodes[child].key_end = key_end;
        if (last)
            j->nodes[last].next = child;
        else
            j->nodes[node].first = child;
        last = child;
        skip_space(j);
        if (j->p < j->n && j->text[j->p] == ',') {
            ++j->p;
            continue;
        }
        if (j->p < j->n && j->text[j->p] == close) break;
        return (size_t)bad(j, "a ',' or the end of the container is missing");
    }
    ++j->p;
    j->nodes[node].end = j->p;
    return node;
}

static size_t parse_value(json *j, size_t depth)
{
    size_t node, start;
    if (depth > MAX_DEPTH) return (size_t)bad(j, "nested too deeply");
    skip_space(j);
    if (j->p >= j->n) return (size_t)bad(j, "the text ends where a value should be");
    start = j->p;
    if (j->text[j->p] == '{' || j->text[j->p] == '[') return parse_container(j, depth);
    if (j->text[j->p] == '"') {
        node = add_node(j, J_STRING, start);
        if (!node || !scan_string(j)) return 0;
    } else if (j->text[j->p] == 't' || j->text[j->p] == 'f' || j->text[j->p] == 'n') {
        const char *word = j->text[j->p] == 't' ? "true" : j->text[j->p] == 'f' ? "false" : "null";
        size_t len = strlen(word);
        if (j->p + len > j->n || memcmp(j->text + j->p, word, len) != 0) return (size_t)bad(j, "an unknown word");
        node = add_node(j, word[0] == 't' ? J_TRUE : word[0] == 'f' ? J_FALSE : J_NULL, start);
        if (!node) return 0;
        j->p += len;
    } else if (j->text[j->p] == '-' || (j->text[j->p] >= '0' && j->text[j->p] <= '9')) {
        node = add_node(j, J_NUMBER, start);
        if (!node) return 0;
        if (j->text[j->p] == '-') ++j->p;
        if (j->p < j->n && j->text[j->p] == '0')
            ++j->p;
        else if (!scan_digits(j))
            return (size_t)bad(j, "a malformed number");
        if (j->p < j->n && j->text[j->p] == '.') {
            ++j->p;
            if (!scan_digits(j)) return (size_t)bad(j, "a malformed number");
        }
        if (j->p < j->n && (j->text[j->p] == 'e' || j->text[j->p] == 'E')) {
            ++j->p;
            if (j->p < j->n && (j->text[j->p] == '+' || j->text[j->p] == '-')) ++j->p;
            if (!scan_digits(j)) return (size_t)bad(j, "a malformed number");
        }
    } else {
        return (size_t)bad(j, "a character that starts no value");
    }
    j->nodes[node].end = j->p;
    return node;
}

/* A string's text with its escapes resolved, as UTF-8, in memory from malloc (NULL if there is none); its length too.
 */
static char *decode(const char *text, size_t start, size_t end, size_t *length)
{
    char *out = malloc(end - start + 1);
    size_t o = 0;
    if (!out) return NULL;
    for (size_t i = start + 1; i + 1 < end; ++i) {
        char c = text[i];
        if (c != '\\') {
            out[o++] = c;
            continue;
        }
        c = text[++i];
        switch (c) {
        case 'b':
            out[o++] = '\b';
            break;
        case 'f':
            out[o++] = '\f';
            break;
        case 'n':
            out[o++] = '\n';
            break;
        case 'r':
            out[o++] = '\r';
            break;
        case 't':
            out[o++] = '\t';
            break;
        case 'u': {
            unsigned long u = hex4(text + i + 1);
            i += 4;
            if (u >= 0xD800 && u <= 0xDBFF && i + 6 < end && text[i + 1] == '\\' && text[i + 2] == 'u' &&
                hex_digit(text[i + 3]) && hex_digit(text[i + 4]) && hex_digit(text[i + 5]) && hex_digit(text[i + 6])) {
                unsigned long low = hex4(text + i + 3);
                if (low >= 0xDC00 && low <= 0xDFFF) {
                    u = 0x10000 + ((u - 0xD800) << 10) + (low - 0xDC00);
                    i += 6;
                }
            }
            if (u < 0x80) {
                out[o++] = (char)u;
            } else if (u < 0x800) {
                out[o++] = (char)(0xC0 | (u >> 6));
                out[o++] = (char)(0x80 | (u & 0x3F));
            } else if (u < 0x10000) {
                out[o++] = (char)(0xE0 | (u >> 12));
                out[o++] = (char)(0x80 | ((u >> 6) & 0x3F));
                out[o++] = (char)(0x80 | (u & 0x3F));
            } else {
                out[o++] = (char)(0xF0 | (u >> 18));
                out[o++] = (char)(0x80 | ((u >> 12) & 0x3F));
                out[o++] = (char)(0x80 | ((u >> 6) & 0x3F));
                out[o++] = (char)(0x80 | (u & 0x3F));
            }
            break;
        }
        default:
            out[o++] = c; /* a quote, a backslash or a slash */
        }
    }
    out[o] = '\0';
    if (length) *length = o;
    return out;
}

/* ---- the report's fields ---- */

/* K_COUNT: a number that is finite and small enough to print as a count; K_METRIC: a finite number, or null, which is
 * read as infinity; K_NUMBER: a finite number. */
typedef enum { K_COUNT, K_METRIC, K_NUMBER, K_STRING, K_ARRAY, K_BOOL } kind;

/* The value of a number, from all of its text (the text is terminated, and strtod stops where the JSON number does). */
static double number_of(const json *j, size_t node)
{
    if (j->nodes[node].type == J_NULL) return INFINITY;
    return strtod(j->text + j->nodes[node].start, NULL);
}

/* A key of the report, spelled out as it is in the text: equal to the key, without allocating (the keys asked for are
 * ASCII, and a key with an escape such as \u0000 is not equal to a shorter key that it begins with). */
static int is_key(const json *j, size_t node, const char *key)
{
    size_t pos = j->nodes[node].key_start + 1, end = j->nodes[node].key_end - 1, k = 0, expected = strlen(key);
    while (pos < end) {
        unsigned long c = (unsigned char)j->text[pos++];
        if (c == '\\') {
            c = (unsigned char)j->text[pos++];
            switch (c) {
            case 'b':
                c = '\b';
                break;
            case 'f':
                c = '\f';
                break;
            case 'n':
                c = '\n';
                break;
            case 'r':
                c = '\r';
                break;
            case 't':
                c = '\t';
                break;
            case 'u':
                c = hex4(j->text + pos);
                pos += 4;
                break;
            default:
                break;
            }
        }
        if (k == expected || c != (unsigned char)key[k]) return 0;
        ++k;
    }
    return k == expected;
}

/* The last member of an object with the given key, as Python's json.loads keeps the last of a repeated key; or 0. */
static size_t member(const json *j, size_t object, const char *key)
{
    size_t found = 0;
    for (size_t m = j->nodes[object].first; m; m = j->nodes[m].next)
        if (is_key(j, m, key)) found = m;
    return found;
}

/* The member of an object with the given key, of the given kind, or 0; the name of a field that fails is kept. */
static size_t field(json *j, size_t object, const char *key, kind want)
{
    size_t m = member(j, object, key);
    if (m) {
        jtype t = j->nodes[m].type;
        double v = t == J_NUMBER || t == J_NULL ? number_of(j, m) : 0;
        if ((want == K_COUNT && t == J_NUMBER && isfinite(v) && v > -9e18 && v < 9e18) ||
            (want == K_METRIC && ((t == J_NUMBER && isfinite(v)) || t == J_NULL)) ||
            (want == K_NUMBER && t == J_NUMBER && isfinite(v)) || (want == K_STRING && t == J_STRING) ||
            (want == K_ARRAY && t == J_ARRAY) || (want == K_BOOL && (t == J_TRUE || t == J_FALSE)))
            return m;
    }
    j->missing = key;
    return 0;
}

/* One entry of the math library table: [function, how many of the arguments differ, of how many, the largest
 * difference]. */
static int libm_entry_ok(const json *j, size_t x)
{
    size_t e = j->nodes[x].first;
    if (j->nodes[x].type != J_ARRAY) return 0;
    for (size_t k = 0; k < 4; ++k, e = j->nodes[e].next) {
        double v;
        if (!e) return 0;
        if (k == 0) {
            if (j->nodes[e].type != J_STRING) return 0;
        } else {
            v = j->nodes[e].type == J_NUMBER ? number_of(j, e) : 0;
            if (j->nodes[e].type != J_NUMBER || !isfinite(v) || v <= -9e18 || v >= 9e18) return 0;
        }
    }
    return e == 0;
}

static size_t count_children(const json *j, size_t node)
{
    size_t n = 0;
    for (size_t c = j->nodes[node].first; c; c = j->nodes[c].next) ++n;
    return n;
}

/* ---- the result as JSON, one space of indent for each level, as Python's json.dump(indent=1) writes it ---- */

static void put_indent(FILE *out, size_t depth)
{
    for (size_t i = 0; i < depth; ++i) fputc(' ', out);
}

static void emit(const json *j, size_t node, size_t depth, FILE *out)
{
    const jnode *nd = &j->nodes[node];
    if (nd->type != J_ARRAY && nd->type != J_OBJECT) {
        fwrite(j->text + nd->start, 1, nd->end - nd->start, out);
        return;
    }
    if (!nd->first) {
        fputs(nd->type == J_ARRAY ? "[]" : "{}", out);
        return;
    }
    fputs(nd->type == J_ARRAY ? "[\n" : "{\n", out);
    for (size_t c = nd->first; c; c = j->nodes[c].next) {
        put_indent(out, depth + 1);
        if (nd->type == J_OBJECT) {
            fwrite(j->text + j->nodes[c].key_start, 1, j->nodes[c].key_end - j->nodes[c].key_start, out);
            fputs(": ", out);
        }
        emit(j, c, depth + 1, out);
        fputs(j->nodes[c].next ? ",\n" : "\n", out);
    }
    put_indent(out, depth);
    fputc(nd->type == J_ARRAY ? ']' : '}', out);
}

static void put_json_string(FILE *out, const char *s, size_t len)
{
    fputc('"', out);
    for (size_t i = 0; i < len; ++i) {
        unsigned char c = (unsigned char)s[i];
        if (c == '"' || c == '\\') {
            fputc('\\', out);
            fputc(c, out);
        } else if (c < 0x20)
            fprintf(out, "\\u%04x", c);
        else
            fputc(c, out);
    }
    fputc('"', out);
}

/* The root object, its members as they came, and then the browser (a member of that name that came is dropped). A write
 * that fails anywhere, in the middle or at the close, is a failure. */
static int write_result(const json *j, size_t root, const char *path, const char *browser, size_t browser_len)
{
    int ok;
    FILE *out = fopen(path, "wb");
    if (!out) return 0;
    fputs("{\n", out);
    for (size_t c = j->nodes[root].first; c; c = j->nodes[c].next) {
        if (is_key(j, c, "browser")) continue;
        put_indent(out, 1);
        fwrite(j->text + j->nodes[c].key_start, 1, j->nodes[c].key_end - j->nodes[c].key_start, out);
        fputs(": ", out);
        emit(j, c, 1, out);
        fputs(",\n", out);
    }
    put_indent(out, 1);
    fputs("\"browser\": ", out);
    put_json_string(out, browser, browser_len);
    fputs("\n}", out);
    ok = !ferror(out);
    if (fclose(out) != 0) ok = 0;
    return ok;
}

/* ---- the console log: its first lines, cut to a width in characters ---- */

static int is_blank(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r'; }

static void print_console(const char *text, size_t len)
{
    size_t from = 0, lines = 0;
    while (len && is_blank(text[len - 1])) --len;
    while (from < len && is_blank(text[from])) ++from;
    if (from >= len) return;
    printf("   console:\n");
    while (from < len && lines < CONSOLE_LINES) {
        size_t to = from, chars = 0, shown;
        while (to < len && text[to] != '\n') ++to;
        shown = to;
        if (shown > from && text[shown - 1] == '\r') --shown;
        for (size_t i = from; i < shown; ++i)
            if (((unsigned char)text[i] & 0xC0) != 0x80 && ++chars > CONSOLE_COLUMNS) {
                shown = i;
                break;
            }
        printf("     %.*s\n", (int)(shown - from), text + from);
        from = to + 1;
        ++lines;
    }
}

/* ---- the log ---- */

/* The text percent-decoded, as urllib.parse.unquote reads it: %XX becomes a byte (a NUL byte too), anything else is
 * kept; its length. */
static char *unquote(const char *s, size_t len, size_t *length)
{
    char *out = malloc(len + 1);
    size_t o = 0;
    if (!out) return NULL;
    for (size_t i = 0; i < len; ++i) {
        if (s[i] == '%' && i + 2 < len && hex_digit(s[i + 1]) && hex_digit(s[i + 2])) {
            out[o++] = (char)(hex4((char[4]){'0', '0', s[i + 1], s[i + 2]}));
            i += 2;
        } else {
            out[o++] = s[i];
        }
    }
    out[o] = '\0';
    *length = o;
    return out;
}

/* ASCII white space as Python's \s sees it (a NUL byte is not). The page writes its report with encodeURIComponent, so
 * that the request holds no other white space. */
static int is_space_char(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v'; }

/* The first text in the log that follows "selftest-report?", runs on without a space, and is followed by " HTTP". */
static int find_report(const char *log, size_t n, size_t *start, size_t *len)
{
    static const char key[] = "selftest-report?";
    size_t klen = sizeof key - 1;
    for (size_t i = 0; i + klen < n; ++i) {
        size_t e;
        if (memcmp(log + i, key, klen) != 0) continue;
        for (e = i + klen; e < n && !is_space_char(log[e]); ++e) {
        }
        if (e > i + klen && e + 5 <= n && memcmp(log + e, " HTTP", 5) == 0) {
            *start = i + klen;
            *len = e - (i + klen);
            return 1;
        }
    }
    return 0;
}

static void trim(const char *s, const char **from, size_t *len)
{
    size_t n = strlen(s), a = 0;
    while (n && (is_blank(s[n - 1]) || s[n - 1] == '\v' || s[n - 1] == '\f')) --n;
    while (a < n && (is_blank(s[a]) || s[a] == '\v' || s[a] == '\f')) ++a;
    *from = s + a;
    *len = n - a;
}

/* The fields of the report that are printed or tested. */
typedef struct {
    double values, cases, max_rel, max_abs, stack_size, stack_peak, milliseconds, smoked;
    size_t failed, errors, libm, peak_case;
    int data_above, overflow_trapped, pass;
} fields;

/* Reads the fields; 0, with the name of the one at fault in j->missing, if one is absent or of the wrong kind. */
static int read_fields(json *j, size_t root, fields *f)
{
    size_t m;
    memset(f, 0, sizeof *f);
#define GET(var, key, how) ((m = field(j, root, key, how)) && ((var) = number_of(j, m), 1))
    if (!GET(f->values, "values", K_COUNT) || !GET(f->cases, "cases", K_COUNT) ||
        !GET(f->max_rel, "maxRel", K_METRIC) || !GET(f->max_abs, "maxAbs", K_METRIC) ||
        !GET(f->stack_size, "stackSize", K_COUNT) || !GET(f->stack_peak, "stackPeak", K_COUNT) ||
        !GET(f->milliseconds, "milliseconds", K_NUMBER))
        return 0;
#undef GET
    if (!(f->failed = field(j, root, "failed", K_ARRAY)) || !(f->libm = field(j, root, "libm", K_ARRAY)) ||
        !(f->errors = field(j, root, "errors", K_ARRAY)) || !(f->peak_case = field(j, root, "stackPeakCase", K_STRING)))
        return 0;
    if (!(m = field(j, root, "dataAbove", K_BOOL))) return 0;
    f->data_above = j->nodes[m].type == J_TRUE;
    if (!(m = field(j, root, "overflowTrapped", K_BOOL))) return 0;
    f->overflow_trapped = j->nodes[m].type == J_TRUE;
    if (!(m = field(j, root, "pass", K_BOOL))) return 0;
    f->pass = j->nodes[m].type == J_TRUE;
    if (member(j, root, "smoked")) { /* optional, but not to be mistaken for absent when it is there and wrong */
        if (!(m = field(j, root, "smoked", K_COUNT))) return 0;
        f->smoked = number_of(j, m);
    }
    return 1;
}

int main(int argc, char **argv)
{
    int status = 1;
    char *log = NULL, *report = NULL, *console = NULL, *peak_case = NULL;
    size_t log_len = 0, report_len = 0, console_len = 0, start, len, root, browser_len;
    const char *browser;
    json j;
    fields f;
    int first = 1;

    if (argc != 5) {
        fprintf(stderr, "usage: %s <server log> <result JSON> <console log> <browser version>\n", argv[0]);
        return 2;
    }
    memset(&j, 0, sizeof j);
    log = slurp(argv[1], &log_len);
    if (!log || !find_report(log, log_len, &start, &len)) {
        fprintf(stderr, "   the page reported no result: see %s and %s\n", argv[1], argv[3]);
        goto done;
    }
    report = unquote(log + start, len, &report_len);
    if (!report) {
        fprintf(stderr, "   out of memory\n");
        goto done;
    }
    j.text = report;
    j.n = report_len;
    j.count = j.cap = 1; /* the pool starts with its unused node 0 */
    j.nodes = calloc(1, sizeof *j.nodes);
    if (!j.nodes) goto no_memory;
    root = parse_value(&j, 0);
    if (root) {
        skip_space(&j);
        if (j.p < j.n) {
            root = 0;
            bad(&j, "text after the report");
        }
    }
    if (!root || j.nodes[root].type != J_OBJECT) {
        fprintf(stderr, "   the page's report could not be read as a JSON object: %s, at byte %zu\n",
                j.error ? j.error : "it is not an object", j.error_at);
        goto done;
    }
    /* as the Python did, the result is saved before any of its fields is looked at */
    trim(argv[4], &browser, &browser_len);
    if (!write_result(&j, root, argv[2], browser, browser_len)) {
        fprintf(stderr, "   cannot write %s\n", argv[2]);
        goto done;
    }
    if (!read_fields(&j, root, &f)) {
        fprintf(stderr, "   the page's report lacks the field %s, or it has it of the wrong kind\n", j.missing);
        goto done;
    }
    for (size_t x = j.nodes[f.libm].first; x; x = j.nodes[x].next)
        if (!libm_entry_ok(&j, x)) {
            fprintf(stderr, "   the page's report has a malformed entry for the math library\n");
            goto done;
        }
    for (size_t list = 0; list < 2; ++list)
        for (size_t e = j.nodes[list ? f.errors : f.failed].first; e; e = j.nodes[e].next)
            if (j.nodes[e].type != J_STRING) {
                fprintf(stderr, "   the page's report has a message that is not text\n");
                goto done;
            }
    if (f.pass && (!isfinite(f.max_rel) || !isfinite(f.max_abs))) { /* null is read as infinity */
        fprintf(stderr, "   the page's report passes, and holds an infinite difference\n");
        goto done;
    }
    peak_case = decode(j.text, j.nodes[f.peak_case].start, j.nodes[f.peak_case].end, NULL);
    if (!peak_case) goto no_memory;

    printf("   %.*s: %lld values in %lld cases; largest relative difference %.3g, largest absolute %.3g; %zu cases "
           "outside their guard\n",
           (int)browser_len, browser, (long long)f.values, (long long)f.cases, f.max_rel, f.max_abs,
           count_children(&j, f.failed));
    printf("   math library, functions that differ: ");
    for (size_t x = j.nodes[f.libm].first; x; x = j.nodes[x].next) {
        size_t name = j.nodes[x].first, differ = j.nodes[name].next, of = j.nodes[differ].next, ulp = j.nodes[of].next;
        char *label;
        if (number_of(&j, differ) == 0) continue;
        label = decode(j.text, j.nodes[name].start, j.nodes[name].end, NULL);
        if (!label) goto no_memory;
        printf("%s%s %lld/%lld (%lld ulp)", first ? "" : ", ", label, (long long)number_of(&j, differ),
               (long long)number_of(&j, of), (long long)number_of(&j, ulp));
        free(label);
        first = 0;
    }
    printf("\n");
    printf("   stack %lld bytes, placed first: %s; largest use %lld (%s); an overflow traps: %s\n",
           (long long)f.stack_size, f.data_above ? "True" : "False", (long long)f.stack_peak, peak_case,
           f.overflow_trapped ? "True" : "False");
    printf("   the check's cases took %.1f s; controls moved: %lld; errors in the page: %zu\n", f.milliseconds / 1000,
           (long long)f.smoked, count_children(&j, f.errors));
    for (size_t list = 0; list < 2; ++list)
        for (size_t e = j.nodes[list ? f.errors : f.failed].first; e; e = j.nodes[e].next) {
            char *text = decode(j.text, j.nodes[e].start, j.nodes[e].end, NULL);
            if (!text) goto no_memory;
            printf("     %s\n", text);
            free(text);
        }
    console = slurp(argv[3], &console_len);
    if (!console) {
        fprintf(stderr, "   cannot read %s\n", argv[3]);
        goto done;
    }
    print_console(console, console_len);
    if (!f.pass) {
        fprintf(stderr, "FAIL\n");
        goto done;
    }
    printf("PASS\n");
    status = 0;
    goto done;
no_memory:
    fprintf(stderr, "   out of memory\n");
done:
    free(log);
    free(report);
    free(console);
    free(peak_case);
    free(j.nodes);
    return status;
}
