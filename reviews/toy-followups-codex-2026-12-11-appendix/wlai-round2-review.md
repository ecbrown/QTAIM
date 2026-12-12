# Review by the Wolfram AI (LLMSynthesize through Wolfram AI Access, model gpt-5.4, review server)
Run 2026-12-11T23:49:17 from Wolfram Language 15.0.1 for Linux x86 (64-bit) (July 2, 2026); elapsed 57 s.
Inlined files and SHA-256:
```
./prompt.md  65f18a08d841dad8a193513e91a3f3c4a5afcca4a4e28ad0c930f38c950f35dd
./check.sh.diff  51c22e144e7b8b639e2bbbc651e911aafcfffaca51404dff4c6b93c8fdc4ebd7
./test_check_tools.sh.diff  33ed9dfdbab83848e3ed7aafb2bccbe56333ffad563c85647f3a748d4597ae54
./original-python-article.txt  e9be5d8f7b71d534f19e4a527522f63f62ea3f634f78e643c6184726510b2735
./last_cpus.sh.txt  60efd0c889ebfda6dc013e51847aa49e79b9968fb1ace7f76c1ee8996f0cb79b
./original-python-report.txt  2fbfbb782723a27e0521b3b22ad6c265d03a9ca5b152acf1a2a4d71b6f7ffbe4
./AGENTS-rules.md  c29e561291fcc0301a8c5e0e0344958b8f33e615e44816ad559257d75ae7b578
./previous-review-and-dispositions.md  aa06171540f9e0b9dcc90015a0e8ba652e47dc67a81d66a6a5597a8cf7a96ce3
./check.sh.txt  258d2b7b3c16e81f15089d093e6220ca0af74ee091efa1c4027d6a009f9a2ad4
./dispositions-codex-round1.md  c1372e8cc36b8f72a59a83a8bc0e1c3f6c6ca4dabce12e513a5509610f817334
./check_article.c  dc23a6941db1a65b9db67427f7fe8fbb2ef48760b6fc45fe51c3c1943000d5c7
./results.txt  f571dde11864b630b89330fc8255ee527c1d8278cf6ccde3308b13e7cbcad51e
./test_check_tools.sh.txt  56b179a2ee2829d79124ae18c22249fef0974cbacd39f70977a972fc9cc5b5c8
./review-codex-round1.md  7a342cd07b8f641a294d79a0b6738ac9508cc836d201dc4a283a0ca7e2e8d307
./check_report.c  ae4ddd9e8af728577a48581ec86cbd3bef06e11590c4d06837bc62220860dc38
```


VERDICT: PASS

H1. right

```c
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
```

The `cap + 1` allocation and doubling are guarded against overflow by `cap > (SIZE_MAX - 1) / 2`, all failure paths free the buffer and return `NULL`, `buf[n]` is set only on success, `*len` is set only on success, and `ferror(f)` is checked before success is returned.

H2. right

```c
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
```

```c
static size_t add_node(json *j, jtype type, size_t start)
{
    if (j->count == j->cap) {
        size_t cap;
        jnode *grown;
        if (j->cap > SIZE_MAX / 2 / sizeof *grown) return (size_t)bad(j, "the report is too large");
        cap = j->cap ? 2 * j->cap : 256;
        grown = realloc(j->nodes, cap * sizeof *grown);
        if (!grown) return (size_t)bad(j, "out of memory");
        j->nodes = grown;
        j->cap = cap;
    }
    j->nodes[j->count] = (jnode){type, start, start, 0, 0, 0, 0};
    return j->count++;
}
```

```c
    j.count = j.cap = 1; /* the pool starts with its unused node 0 */
    j.nodes = calloc(1, sizeof *j.nodes);
```

The tree stores only indexes, not pointers into the pool, so a `realloc` cannot invalidate saved links. Node 0 is explicitly unused, the first real growth is from capacity 1 to 256, and the size guard prevents overflow in `cap * sizeof *grown`.

H3. right

```c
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
```

This rejects control characters, validates the allowed escapes, requires four hex digits after `\u`, rejects a backslash before end of input or before a NUL byte, and reports a string that never closes.

H4. right

```c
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
```

```c
/* The value of a number, from all of its text (the text is terminated, and strtod stops where the JSON number does). */
static double number_of(const json *j, size_t node)
{
    if (j->nodes[node].type == J_NULL) return INFINITY;
    return strtod(j->text + j->nodes[node].start, NULL);
}
```

The grammar accepts a single leading zero and then stops the token, rejects `"-"` alone because digits must follow, requires at least one digit after `.`, and validates the exponent digits. `strtod` starts at the token's first character, and the parser has already made the token end at the first non-number character, so it cannot read into another JSON token in a valid parse.

H5. right

```c
#define MAX_DEPTH 64
```

```c
static size_t parse_value(json *j, size_t depth)
{
    size_t node, start;
    if (depth > MAX_DEPTH) return (size_t)bad(j, "nested too deeply");
```

```c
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
```

```c
    ++j->p;
    skip_space(j);
    if (j->p < j->n && j->text[j->p] == close) {
        ++j->p;
        j->nodes[node].end = j->p;
        return node;
    }
```

```c
    root = parse_value(&j, 0);
    if (root) {
        skip_space(&j);
        if (j.p < j.n) {
            root = 0;
            bad(&j, "text after the report");
        }
    }
```

Depth is capped, missing keys in objects are rejected, siblings are linked by index in insertion order, empty arrays and objects are handled, a trailing comma is rejected because the next iteration requires a value or key, and `main` rejects any text after the parsed value.

H6. right

```c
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
```

```c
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
```

The output buffer is sized to the input span, which is enough because every supported escape decodes to at most four UTF-8 bytes from six source bytes. The loop bound `i + 1 < end` keeps reads within the quoted string, the four hex digits after `\u` are read at fixed positions already validated by `scan_string`, and surrogate pairs are combined when a valid low surrogate follows.

H7. right

```c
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
```

```c
static size_t member(const json *j, size_t object, const char *key)
{
    size_t found = 0;
    for (size_t m = j->nodes[object].first; m; m = j->nodes[m].next)
        if (is_key(j, m, key)) found = m;
    return found;
}
```

Keys are compared with escapes resolved and by explicit decoded length, so an embedded NUL does not collapse the name to a prefix. The last repeated key wins because `found` is updated on every match, and no allocation is used in key lookup.

H8. right

```c
/* K_COUNT: a number that is finite and small enough to print as a count; K_METRIC: a finite number, or null, which is
 * read as infinity; K_NUMBER: a finite number. */
typedef enum { K_COUNT, K_METRIC, K_NUMBER, K_STRING, K_ARRAY, K_BOOL } kind;
```

```c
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
```

The bounds for count-like numbers are explicit, `null` is accepted only for `K_METRIC`, and plain `K_NUMBER` still requires a finite JSON number.

H9. right

```c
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
```

It walks exactly four elements by index, rejects entries with fewer or more elements, and only converts numeric positions after checking `j->nodes[e].type == J_NUMBER`, so the casts and reads are guarded.

H10. right

```c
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
```

```c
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
```

An existing `"browser"` member from the page is skipped and a new one is appended. Mid-write failure is caught via `ferror(out)`, close failure via `fclose`, and the browser string is escaped by `put_json_string`.

H11. right

```c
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
```

```c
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
```

```c
static void trim(const char *s, const char **from, size_t *len)
{
    size_t n = strlen(s), a = 0;
    while (n && (is_blank(s[n - 1]) || s[n - 1] == '\v' || s[n - 1] == '\f')) --n;
    while (a < n && (is_blank(s[a]) || s[a] == '\v' || s[a] == '\f')) ++a;
    *from = s + a;
    *len = n - a;
}
```

`unquote` percent-decodes only complete `%XX` triplets, so a trailing or near-trailing `%` is left literal; `%00` becomes a NUL byte and its length is preserved separately. `find_report` implements the stated `selftest-report\?(\S+) HTTP` logic over ASCII whitespace, and `trim` removes leading and trailing blank characters.

H12. right

```c
int main(int argc, char **argv)
{
    int status = 1;
    char *log = NULL, *report = NULL, *console = NULL, *peak_case = NULL;
    size_t log_len = 0, report_len = 0, console_len = 0, start, len, root, browser_len;
    const char *browser;
    json j;
    fields f;
    int first = 1;
```

```c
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
```

```c
    j.nodes = calloc(1, sizeof *j.nodes);
    if (!j.nodes) goto no_memory;
```

```c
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
```

```c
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
```

```c
    console = slurp(argv[3], &console_len);
    if (!console) {
        fprintf(stderr, "   cannot read %s\n", argv[3]);
        goto done;
    }
```

```c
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
```

Every `goto done` and `goto no_memory` reaches a common cleanup that frees all allocated objects, and `status` stays 1 on every path except the printed `PASS`. The result is written before fields are read, console-log read failure prints `cannot read ...` and exits 1, and a passing report with an infinite difference is explicitly rejected.

H13. right

```c
static size_t field(json *j, size_t object, const char *key, kind want)
{
    size_t m = member(j, object, key);
    if (m) {
        jtype t = j->nodes[m].type;
        double v = t == J_NUMBER || t == J_NULL ? number_of(j, m) : 0;
        if ((want == K_COUNT && t == J_NUMBER && isfinite(v) && v > -9e18 && v < 9e18) ||
```

```c
    printf("   %.*s: %lld values in %lld cases; largest relative difference %.3g, largest absolute %.3g; %zu cases "
           "outside their guard\n",
           (int)browser_len, browser, (long long)f.values, (long long)f.cases, f.max_rel, f.max_abs,
           count_children(&j, f.failed));
```

```c
        printf("%s%s %lld/%lld (%lld ulp)", first ? "" : ", ", label, (long long)number_of(&j, differ),
               (long long)number_of(&j, of), (long long)number_of(&j, ulp));
```

```c
    printf("   stack %lld bytes, placed first: %s; largest use %lld (%s); an overflow traps: %s\n",
           (long long)f.stack_size, f.data_above ? "True" : "False", (long long)f.stack_peak, peak_case,
           f.overflow_trapped ? "True" : "False");
    printf("   the check's cases took %.1f s; controls moved: %lld; errors in the page: %zu\n", f.milliseconds / 1000,
           (long long)f.smoked, count_children(&j, f.errors));
```

The values cast to `long long` come only from fields validated as finite and between `-9e18` and `9e18`, which is within `long long` range on the intended common targets. `%.*s` uses `(int)browser_len`, and that length comes from a command-line string length that cannot plausibly exceed `INT_MAX` here; `%.3g` on infinity is well-defined by the C library and is intentionally used after `null` is read as `INFINITY`.

H14. right

```c
 * two members of one name, so does this program. Nothing is made up: a field that cannot be read, an allocation or a
 * write that fails, and a console log that cannot be read all end the check with 1.
```

```c
    if (!read_fields(&j, root, &f)) {
        fprintf(stderr, "   the page's report lacks the field %s, or it has it of the wrong kind\n", j.missing);
        goto done;
    }
```

```c
    if (!write_result(&j, root, argv[2], browser, browser_len)) {
        fprintf(stderr, "   cannot write %s\n", argv[2]);
        goto done;
    }
```

```c
no_memory:
    fprintf(stderr, "   out of memory\n");
done:
    free(log);
    free(report);
    free(console);
    free(peak_case);
    free(j.nodes);
    return status;
```

On this reading I did not find a path that invents a value after a failure or forces a success verdict. I also did not find a definite undefined-behavior path in the inlined code; the index-based pool, bounded scans, and checked conversions cover the listed hazards.

H15. right

```c
#define CHUNK 65536
```

```c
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
```

```c
static int check_xml(const unsigned char *article, size_t n)
{
    XML_Parser parser = XML_ParserCreateNS("UTF-8", '}');
    size_t used = 0;
    int ok;
```

```c
    ok = XML_Parse(parser, PREFIX, (int)(sizeof PREFIX - 1), XML_FALSE) == XML_STATUS_OK;
    while (ok && used < n) {
        size_t chunk = n - used < CHUNK ? n - used : CHUNK;
        ok = XML_Parse(parser, (const char *)article + used, (int)chunk, XML_FALSE) == XML_STATUS_OK;
        used += chunk;
    }
    if (ok) ok = XML_Parse(parser, SUFFIX, (int)(sizeof SUFFIX - 1), XML_TRUE) == XML_STATUS_OK;
```

The file reader grows safely, checks `ferror`, and handles a file of exactly 65536 bytes by growing after a full read and then stopping on the next short read. An empty file is allowed through to `check_xml`, which then parses just `<root></root>`. The casts to `int` are safe because XML input is fed in chunks of at most `CHUNK` and the fixed prefix/suffix lengths are tiny.

H16. right

```c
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
```

```c
#if XML_MAJOR_VERSION > 2 || (XML_MAJOR_VERSION == 2 && XML_MINOR_VERSION >= 9)
#define CURRENT_LINE(parser) XML_GetCurrentLineNumber64(parser)
#define CURRENT_COLUMN(parser) XML_GetCurrentColumnNumber64(parser)
#else
#define CURRENT_LINE(parser) XML_GetCurrentLineNumber(parser)
#define CURRENT_COLUMN(parser) XML_GetCurrentColumnNumber(parser)
#endif
```

This uses Expat's namespace parser, parses with the synthetic `<root>` wrapper in pieces, makes the final `XML_TRUE` call, prints Expat's error text, adjusts the reported column for the wrapper prefix on line 1, guards the 64-bit position API by version, and frees the parser on every path after creation.

H17. right

```c
static int has_at(const unsigned char *s, size_t n, size_t i, const char *text)
{
    size_t len = strlen(text);
    return i <= n && len <= n - i && memcmp(s + i, text, len) == 0;
}
```

```c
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
```

```c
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
```

```c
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
```

All loops make progress, `memcmp` is guarded by `len <= n - i`, and the `<code>.*?</code>` removal is matched by skipping from `<code>` to the first later `</code>` across any bytes including newlines. The color scan is likewise bounded.

H18. right

```c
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
```

```c
    char reasons[4096] = "";
```

```c
        if (used) {
            fprintf(stderr, "   the article has %s\n", reasons);
            ++problems;
        }
```

The appended value is clamped to 200 bytes, `snprintf` keeps the buffer terminated when `room` is nonzero, and `*used` is clamped to `size - 1` so later appends remain bounded. In `main`, the buffer is only printed if reasons were added.

H19. right

```bash
set -euo pipefail
```

```bash
mkdir -p "$ROOT/build"
WORK=$(mktemp -d "$ROOT/build/toyweb-check.XXXXXX")
BIN=$WORK/bin
RFWB=${RFWB:-<the folder of the research code>}
CHROME=${CHROME:-$(command -v google-chrome-stable || command -v chromium || true)}
[ -n "$CHROME" ] || { echo "   no Chrome or Chromium found: set CHROME" >&2; exit 1; }
CC_NATIVE=${CC_NATIVE:-gcc}
QUERY=selftest
[ "${1:-}" = smoke ] && QUERY="selftest&smoke"
# two processors of those allowed here, at low priority
CPUS=${TOYWEB_CPUS:-$("$ROOT/dev/toyweb/last_cpus.sh")}
LOW=(nice -n 10 taskset -c "$CPUS")
SERVER=
BROWSER=
PROFILE=
```

```bash
cleanup() {
    if [ -n "$BROWSER" ]; then kill "$BROWSER" 2>/dev/null || true; wait "$BROWSER" 2>/dev/null || true; fi
    if [ -n "$SERVER" ]; then kill "$SERVER" 2>/dev/null || true; fi
    if [ -n "$PROFILE" ]; then rm -rf "$PROFILE" || true; fi
}
trap cleanup EXIT
```

```bash
# shellcheck disable=SC2086 # the settings of Expat are words
"$CC_NATIVE" -std=c17 -O2 -Wall -Wextra -Wpedantic -Wshadow -Werror=vla ${EXPAT_CFLAGS:-} dev/toyweb/check_article.c \
    -o "$BIN/check_article" ${EXPAT_LIBS:--lexpat}
"$CC_NATIVE" -std=c17 -O2 -Wall -Wextra -Wpedantic -Wshadow -Werror=vla dev/toyweb/check_report.c -o "$BIN/check_report"
```

```bash
CHROME_VERSION=$(timeout --kill-after=5 10 "$CHROME" --version) ||
    { echo "   $CHROME gave no version in 10 s" >&2; exit 1; }
```

```bash
"${LOW[@]}" python3 -B -I -u -m http.server 0 --bind 127.0.0.1 --directory "$ROOT/preview" \
    > "$WORK/server.out" 2> "$WORK/server.log" &
SERVER=$!
```

```bash
"${LOW[@]}" timeout --kill-after=5 1800 "$CHROME" --headless=new --user-data-dir="$PROFILE" --no-first-run \
    --no-default-browser-check --disable-extensions --disable-sync --disable-background-networking \
    --disable-component-update --window-size=1280,900 --enable-logging=stderr --log-level=0 \
    "http://127.0.0.1:$PORT/$SLUG/index.html?$QUERY&report" > "$WORK/chrome.out" 2> "$WORK/chrome.log" &
BROWSER=$!
```

```bash
kill "$BROWSER" 2>/dev/null || true
wait "$BROWSER" 2>/dev/null || true
BROWSER=
```

No variable is used before being set; `$WORK`, `"${LOW[@]}"`, `${EXPAT_CFLAGS:-}`, and `${EXPAT_LIBS:--lexpat}` are used consistently with the intended word-splitting. Expected failures under `set -e` are protected by `|| ...`, `if`, or `|| true`; the explicit `wait` is on `$BROWSER`, and cleanup kills only the script's recorded child PIDs `$BROWSER` and `$SERVER`.

H20. right

```sh
# says NAME PATTERN FILE: the file must hold the pattern (a line of the last command's output, or of a file it wrote)
says() {
    if grep -q -e "$2" "$3"; then pass "$1"; else fail "$1: '$2' is not in $(basename "$3")"; fi
}
```

```sh
with_added rejects "one namespace written two ways, for one attribute twice" '<p xmlns:a="urn:x" xmlns:b="urn:&#120;" a:x="1" b:x="2"/>'
with_added rejects "the default namespace bound to the XML namespace" '<p xmlns="http://www.w3.org/XML/1998/namespace"/>'
with_added accepts "the prefix xml bound to its namespace, written with a character reference" \
    '<p xmlns:xml="http://www.w3.org/XML/1998/namespac&#101;" xml:lang="en"/>'
with_added rejects "a processing instruction whose target has a colon" '<?a:b?>'
ATTRIBUTES=$(i=0; while [ "$i" -lt 257 ]; do printf ' a%d=""' "$i"; i=$((i + 1)); done)
with_added accepts "an element with 257 attributes" "<p$ATTRIBUTES/>"
```

```sh
report_with accepts "a report without the count of controls moved" "$(printf '%s' "$GOOD" | sed 's/,"smoked":3}$/}/')"
```

```sh
report_with rejects "a verdict given twice, the last one fail" "$(printf '%s' "$GOOD" | sed 's/}$/,"pass":false}/')"
report_with accepts "a verdict given twice, the last one pass" "$(printf '%s' "$GOOD" | sed 's/"pass":true/"pass":false/; s/}$/,"pass":true}/')"
report_with rejects "a verdict whose name has a NUL after pass" "$(printf '%s' "$GOOD" | sed 's/"pass":true/"pass\\u0000x":true/')"
report_with rejects "a NUL byte and more text after the report" "${GOOD}%00garbage"
report_with rejects "a count of controls moved that is null" "$(printf '%s' "$GOOD" | sed 's/"smoked":3/"smoked":null/')"
report_with rejects "a count of controls moved that is a string" "$(printf '%s' "$GOOD" | sed 's/"smoked":3/"smoked":"oops"/')"
ZEROS=$(i=0; while [ "$i" -lt 70 ]; do printf 0; i=$((i + 1)); done)
report_with accepts "a count of values written with 70 zeros before its exponent" "$(printf '%s' "$GOOD" | sed "s/\"values\":10,/\"values\":1.${ZEROS}e4,/")"
says "its whole number is read, not its first 63 characters" ' 10000 values in 2 cases' "$TMP/out"
report_with accepts "a relative difference of 1e20, which is no count" "$(printf '%s' "$GOOD" | sed 's/"maxRel":1e-15/"maxRel":1e20/')"
says "it is printed as it is" 'relative difference 1e+20,' "$TMP/out"
# a failing run: a scale of 0 and values that differ make the page's compare() give an infinite relative difference, and JSON null
report_with rejects "a failing report whose relative difference is null" "$(printf '%s' "$GOOD" | sed 's/"maxRel":1e-15/"maxRel":null/; s/"pass":true/"pass":false/')"
says "it prints that difference as infinite" 'relative difference inf,' "$TMP/out"
says "it saves the report with its null" '^ "maxRel": null,$' "$TMP/selftest.json"
report_with rejects "a report that passes with a relative difference that is null" "$(printf '%s' "$GOOD" | sed 's/"maxRel":1e-15/"maxRel":null/')"
report_with rejects "a report whose count of values is null" "$(printf '%s' "$GOOD" | sed 's/"values":10/"values":null/')"
```

```sh
rejects "a good report whose result file cannot be opened" "$REPORT_CHECK" "$LOG" "$TMP/no-such-folder/selftest.json" "$CONSOLE" "Browser 1"
if [ -w /dev/full ]; then
    # a result of exactly 4097 bytes: the first 4096 go out when the buffer is full (and fail), and the last byte at the close
    # (the first version of this program called that a success, because only the close was looked at)
    xs() { i=0; while [ "$i" -lt "$1" ]; do printf x; i=$((i + 1)); done; }
    log_of "$(printf '%s' "$GOOD" | sed "s/\"failed\":\[\]/\"failed\":[\"$(xs 1)\"]/")"
    "$REPORT_CHECK" "$LOG" "$TMP/size.json" "$CONSOLE" "Browser 1" > /dev/null 2>&1
    LENGTH=$((4097 - $(wc -c < "$TMP/size.json") + 1))
    log_of "$(printf '%s' "$GOOD" | sed "s/\"failed\":\[\]/\"failed\":[\"$(xs "$LENGTH")\"]/")"
    "$REPORT_CHECK" "$LOG" "$TMP/size.json" "$CONSOLE" "Browser 1" > /dev/null 2>&1
    [ "$(wc -c < "$TMP/size.json")" -eq 4097 ] || fail "the result that was to have 4097 bytes has $(wc -c < "$TMP/size.json")"
    rejects "a good report whose result of 4097 bytes cannot be written in full" "$REPORT_CHECK" "$LOG" /dev/full "$CONSOLE" "Browser 1"
else
    echo "   skipped: there is no /dev/full to write a result to"
fi
log_of "$GOOD"
rejects "a good report with no console log to read" "$REPORT_CHECK" "$LOG" "$TMP/selftest.json" "$TMP/no-such-console" "Browser 1"
```

```sh
# taskset accepts a list when it names one processor that is allowed, so each of the four is asked for alone
if taskset -c 0 true 2> /dev/null && taskset -c 1 true 2> /dev/null && taskset -c 2 true 2> /dev/null && taskset -c 3 true 2> /dev/null; then
```

The added cases name a concrete command and expected acceptance or rejection, and the helper `rejects` checks specifically for exit status 1 rather than treating any failure as success. The `says` checks also guard against passing for the wrong reason in several acceptance cases by inspecting output or written files.

Not checkable here:
- I could not independently run the C programs, shell scripts, or tests; runtime behavior, sanitizer results, compiler-specific warnings, and Chrome/Chromium behavior are only checkable from the supplied text.
- I could not verify non-inlined external tools and environments such as `timeout`, `taskset`, `curl`, `python3`, libexpat behavior on this host, or `/dev/full`.
- I could not inspect any non-inlined files beyond those listed in the package.