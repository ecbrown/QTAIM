/*
 * check_report.c -- the page's agreement report, for check.sh. The page asks the local server that serves it for
 * "selftest-report?" followed by its result as URL-encoded JSON, and the server logs the request. This finds the
 * request in the log, writes the result as JSON with the browser's name added, prints its figures and the page's own
 * verdict, and exits with 1 unless that verdict is pass and the report is whole.
 *
 * The page writes true and false for its flags and, for each entry of the table of the math library, a name and three
 * numbers. Its other numbers are numbers too, except that JSON has no infinity: a run in which a relative difference is
 * infinite (a scale of 0 and values that differ) writes null for it. A report with a null, or with a field of another
 * kind, is rejected with a message, as the Python that this program replaced rejected the null (with a traceback). That
 * Python let some other reports through by accident of its duck typing (a number taken as a verdict, an entry of the
 * table never looked at when its count was 0); this program does not.
 *
 * Usage: check_report <server log> <result JSON to write> <browser console log> <browser version text>
 * SPDX-License-Identifier: MIT
 */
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
    const char *text;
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
        size_t cap = j->cap ? 2 * j->cap : 256;
        jnode *grown = realloc(j->nodes, cap * sizeof *grown);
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
            } else if (!strchr("\"\\/bfnrt", j->text[j->p])) {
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

/* A string's text with its escapes resolved, as UTF-8, in memory from malloc. */
static char *decode(const char *text, size_t start, size_t end)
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
    return out;
}

/* ---- the report's fields ---- */

typedef enum { K_NUMBER, K_STRING, K_ARRAY, K_BOOL } kind;

static double number_of(const json *j, size_t node)
{
    char buf[64];
    size_t len = j->nodes[node].end - j->nodes[node].start;
    if (len >= sizeof buf) len = sizeof buf - 1;
    memcpy(buf, j->text + j->nodes[node].start, len);
    buf[len] = '\0';
    return strtod(buf, NULL);
}

/* A number that is finite and small enough to be printed as a count. */
static int usable(const json *j, size_t node)
{
    double v = number_of(j, node);
    return v - v == 0 && v > -9e18 && v < 9e18;
}

static int is_key(const json *j, size_t node, const char *key)
{
    char *k = decode(j->text, j->nodes[node].key_start, j->nodes[node].key_end);
    int hit = k && strcmp(k, key) == 0;
    free(k);
    return hit;
}

/* The member of an object with the given key, of the given kind, or 0; the name of a field that fails is kept. */
static size_t field(json *j, size_t object, const char *key, kind want)
{
    for (size_t m = j->nodes[object].first; m; m = j->nodes[m].next) {
        jtype t = j->nodes[m].type;
        if (!is_key(j, m, key)) continue;
        if ((want == K_NUMBER && t == J_NUMBER && usable(j, m)) || (want == K_STRING && t == J_STRING) ||
            (want == K_ARRAY && t == J_ARRAY) || (want == K_BOOL && (t == J_TRUE || t == J_FALSE)))
            return m;
        break;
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
        if (!e) return 0;
        if (k == 0 ? j->nodes[e].type != J_STRING : (j->nodes[e].type != J_NUMBER || !usable(j, e))) return 0;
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

/* The root object, its members as they came, and then the browser (a member of that name that came is dropped). */
static int write_result(const json *j, size_t root, const char *path, const char *browser, size_t browser_len)
{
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
    return fclose(out) == 0;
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

/* The text percent-decoded, as urllib.parse.unquote reads it: %XX becomes a byte, anything else is kept. */
static char *unquote(const char *s, size_t len)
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
    return out;
}

/* The first text in the log that follows "selftest-report?", runs on without a space, and is followed by " HTTP". */
static int find_report(const char *log, size_t n, size_t *start, size_t *len)
{
    static const char key[] = "selftest-report?";
    size_t klen = sizeof key - 1;
    for (size_t i = 0; i + klen < n; ++i) {
        size_t e;
        if (memcmp(log + i, key, klen) != 0) continue;
        for (e = i + klen; e < n && !strchr(" \t\n\r\f\v", log[e]); ++e) {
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

int main(int argc, char **argv)
{
    size_t log_len = 0, console_len = 0, start, len, root, f_failed, f_errors, f_libm, f_case, f_smoked, browser_len;
    char *log, *report, *console, *peak_case;
    const char *browser;
    json j;
    double values, cases, max_rel, max_abs, stack_size, stack_peak, milliseconds, smoked = 0;
    int data_above, overflow_trapped, pass, first = 1;
    size_t m;

    if (argc != 5) {
        fprintf(stderr, "usage: %s <server log> <result JSON> <console log> <browser version>\n", argv[0]);
        return 2;
    }
    log = slurp(argv[1], &log_len);
    if (!log || !find_report(log, log_len, &start, &len)) {
        fprintf(stderr, "   the page reported no result: see %s and %s\n", argv[1], argv[3]);
        free(log);
        return 1;
    }
    report = unquote(log + start, len);
    free(log);
    if (!report) {
        fprintf(stderr, "   out of memory\n");
        return 1;
    }
    memset(&j, 0, sizeof j);
    j.text = report;
    j.n = strlen(report);
    j.count = j.cap = 1; /* the pool starts with its unused node 0 */
    j.nodes = calloc(1, sizeof *j.nodes);
    root = j.nodes ? parse_value(&j, 0) : 0;
    if (root) {
        skip_space(&j);
        if (j.p < j.n) {
            root = 0;
            bad(&j, "text after the report");
        }
    }
    if (!root || j.nodes[root].type != J_OBJECT) {
        fprintf(stderr, "   the page's report is not a JSON object: %s, at byte %zu\n",
                j.error ? j.error : "it is not an object", j.error_at);
        free(report);
        free(j.nodes);
        return 1;
    }
#define NUM(var, key) ((m = field(&j, root, key, K_NUMBER)) && ((var) = number_of(&j, m), 1))
    if (!NUM(values, "values") || !NUM(cases, "cases") || !NUM(max_rel, "maxRel") || !NUM(max_abs, "maxAbs") ||
        !(f_failed = field(&j, root, "failed", K_ARRAY)) || !(f_libm = field(&j, root, "libm", K_ARRAY)) ||
        !NUM(stack_size, "stackSize") || !(m = field(&j, root, "dataAbove", K_BOOL)) || !NUM(stack_peak, "stackPeak") ||
        !(f_case = field(&j, root, "stackPeakCase", K_STRING)) || !(m = field(&j, root, "overflowTrapped", K_BOOL)) ||
        !NUM(milliseconds, "milliseconds") || !(f_errors = field(&j, root, "errors", K_ARRAY)) ||
        !(m = field(&j, root, "pass", K_BOOL))) {
        fprintf(stderr, "   the page's report lacks the field %s, or it is of the wrong kind\n", j.missing);
        free(report);
        free(j.nodes);
        return 1;
    }
#undef NUM
    data_above = j.nodes[field(&j, root, "dataAbove", K_BOOL)].type == J_TRUE;
    overflow_trapped = j.nodes[field(&j, root, "overflowTrapped", K_BOOL)].type == J_TRUE;
    pass = j.nodes[field(&j, root, "pass", K_BOOL)].type == J_TRUE;
    f_smoked = field(&j, root, "smoked", K_NUMBER);
    if (f_smoked) smoked = number_of(&j, f_smoked);
    for (size_t x = j.nodes[f_libm].first; x; x = j.nodes[x].next)
        if (!libm_entry_ok(&j, x)) {
            fprintf(stderr, "   the page's report has a malformed entry for the math library\n");
            free(report);
            free(j.nodes);
            return 1;
        }
    for (size_t list = 0; list < 2; ++list)
        for (size_t e = j.nodes[list ? f_errors : f_failed].first; e; e = j.nodes[e].next)
            if (j.nodes[e].type != J_STRING) {
                fprintf(stderr, "   the page's report has a message that is not text\n");
                free(report);
                free(j.nodes);
                return 1;
            }

    trim(argv[4], &browser, &browser_len);
    if (!write_result(&j, root, argv[2], browser, browser_len)) {
        fprintf(stderr, "   cannot write %s\n", argv[2]); /* the Python stopped here too, on the failed open */
        free(report);
        free(j.nodes);
        return 1;
    }
    peak_case = decode(j.text, j.nodes[f_case].start, j.nodes[f_case].end);

    printf("   %.*s: %lld values in %lld cases; largest relative difference %.3g, largest absolute %.3g; %zu cases "
           "outside their guard\n",
           (int)browser_len, browser, (long long)values, (long long)cases, max_rel, max_abs,
           count_children(&j, f_failed));
    printf("   math library, functions that differ: ");
    for (size_t x = j.nodes[f_libm].first; x; x = j.nodes[x].next) {
        size_t name = j.nodes[x].first, differ = j.nodes[name].next, of = j.nodes[differ].next, ulp = j.nodes[of].next;
        char *label;
        if (number_of(&j, differ) == 0) continue;
        label = decode(j.text, j.nodes[name].start, j.nodes[name].end);
        printf("%s%s %lld/%lld (%lld ulp)", first ? "" : ", ", label ? label : "", (long long)number_of(&j, differ),
               (long long)number_of(&j, of), (long long)number_of(&j, ulp));
        free(label);
        first = 0;
    }
    printf("\n");
    printf("   stack %lld bytes, placed first: %s; largest use %lld (%s); an overflow traps: %s\n",
           (long long)stack_size, data_above ? "True" : "False", (long long)stack_peak, peak_case ? peak_case : "",
           overflow_trapped ? "True" : "False");
    printf("   the check's cases took %.1f s; controls moved: %lld; errors in the page: %zu\n", milliseconds / 1000,
           (long long)smoked, count_children(&j, f_errors));
    for (size_t list = 0; list < 2; ++list)
        for (size_t e = j.nodes[list ? f_errors : f_failed].first; e; e = j.nodes[e].next) {
            char *text = decode(j.text, j.nodes[e].start, j.nodes[e].end);
            printf("     %s\n", text ? text : "");
            free(text);
        }
    console = slurp(argv[3], &console_len);
    if (console) print_console(console, console_len);
    free(console);
    free(peak_case);
    free(report);
    free(j.nodes);
    if (!pass) {
        fprintf(stderr, "FAIL\n");
        return 1;
    }
    printf("PASS\n");
    return 0;
}
