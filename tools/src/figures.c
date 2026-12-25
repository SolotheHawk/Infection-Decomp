/* figures: rewrite the README's figure blocks from the tools' tables.
 *
 *   figures README FUNCTIONS.TSV REPORT.TSV WALLS.TSV SRCDIR DATA_OBJECTS PENDING_PARKED UNINIT HELPER PROVISIONAL
 *
 * UNINIT, HELPER, PROVISIONAL: `report`'s counts of matches that rest on config/uninit/, on config/helper-regs.tsv and
 * on the provisional rulings.
 * A block is the text between `<!-- figures:begin NAME -->` and `<!-- figures:end NAME -->`; the markers stay.
 * Blocks: status (one row per state, adding up to every target, and the gate and data line), rest (the matches that
 * rest on a table or a provisional ruling). Totals count game and inline functions of the function table, as report
 * does. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define MAXF 8192
#define MAXU 512
static char *rd(const char *p, long *n) {
    FILE *f = fopen(p, "rb"); if (!f) { perror(p); exit(1); }
    fseek(f, 0, SEEK_END); *n = ftell(f); rewind(f);
    char *b = malloc(*n + 1); fread(b, 1, *n, f); b[*n] = 0; fclose(f); return b;
}
static int split(char *line, char **col, int max) {
    int n = 0; char *p = line;
    while (n < max) { col[n++] = p; p = strchr(p, '\t'); if (!p) break; *p++ = 0; }
    return n;
}
static struct { char sym[200], unit[100]; int size; } fn[MAXF]; static int nfn;
static char *units[MAXU]; static int nunit;
static void commas(long v, char *o) { char t[32]; sprintf(t, "%ld", v); int l = strlen(t), c = 0;
    for (int i = 0; i < l; i++) { if (i && (l - i) % 3 == 0) o[c++] = ','; o[c++] = t[i]; } o[c] = 0; }
static const char *word(int n) { static const char *w[] = { "zero","one","two","three","four","five","six","seven","eight","nine" };
    static char b[16]; if (n < 10) return w[n]; sprintf(b, "%d", n); return b; }
static int unit_idx(const char *u) { for (int i = 0; i < nunit; i++) if (!strcmp(units[i], u)) return i; return -1; }

int main(int argc, char **argv) {
    if (argc != 11) { fprintf(stderr, "usage: figures README FUNCTIONS REPORT WALLS SRCDIR DATA PENDING_PARKED UNINIT HELPER PROVISIONAL\n"); return 2; }
    long n; char *ft = rd(argv[2], &n), *col[16], *save;
    long total = 0, bytes = 0;
    for (char *l = strtok_r(ft, "\n", &save); l; l = strtok_r(NULL, "\n", &save)) {
        if (l[0] == '#' || split(l, col, 16) < 7) continue;
        if (strcmp(col[4], "game") && strcmp(col[4], "inline")) continue;
        total++; bytes += atoi(col[2]);
        if (nfn < MAXF) { strncpy(fn[nfn].unit, col[3], 99); strncpy(fn[nfn].sym, col[6], 199); fn[nfn++].size = atoi(col[2]); }
        if (unit_idx(col[3]) < 0 && nunit < MAXU) units[nunit++] = strdup(col[3]);
    }
    long ok = 0, okb = 0, pend = 0;
    char *rt = rd(argv[3], &n);
    for (char *l = strtok_r(rt, "\n", &save); l; l = strtok_r(NULL, "\n", &save)) {
        if (split(l, col, 4) < 3) continue;
        int sz = 0;
        for (int i = 0; i < nfn; i++) if (!strcmp(fn[i].sym, col[1]) && !strcmp(fn[i].unit, col[0])) { sz = fn[i].size; break; }
        if (!sz) for (int i = 0; i < nfn; i++) if (!strcmp(fn[i].sym, col[1])) { sz = fn[i].size; break; }
        if (!strcmp(col[2], "MATCH")) { ok++; okb += sz; }
        else if (!strcmp(col[2], "MATCH-PENDING")) pend++;
    }
    int withsrc = 0;
    for (int i = 0; i < nunit; i++) { char p[600]; struct stat st; snprintf(p, sizeof p, "%s/%s", argv[5], units[i]);
        if (!stat(p, &st)) withsrc++; }
    /* walls: every parked function, and the empty bodies among them */
    long wtot = 0, unw = 0;
    char *wt = rd(argv[4], &n);
    for (char *l = strtok_r(wt, "\n", &save); l; l = strtok_r(NULL, "\n", &save)) {
        int c = split(l, col, 16); if (c < 4) continue;
        wtot++;
        if (strstr(col[3], "unwritten")) unw++;
    }
    long pp = atol(argv[7]), walls = wtot - unw - pp;
    /* no source yet: the empty bodies, and every function of a unit that has no file */
    long none = total - ok - pend - wtot + unw;
    char a[32], b[32], g[32];
    commas(total, a); commas(ok, b); commas(atol(argv[6]), g);

    char m[4096], rs[1024];
    snprintf(m, sizeof m,
        "| state | functions |\n|---|---|\n"
        "| **matched** | **%s of %s (%.2f%%)**, %.2f%% of the code bytes |\n"
        "| byte-exact, but held back by the code rules | %ld |\n"
        "| written, not matching yet | %ld |\n"
        "| not written yet | %ld (%d of %d source files are still missing) |\n\n"
        "With the matched code in place and retail's own bytes everywhere else, the rebuilt executable and its four overlays\n"
        "are identical to retail's. So are all %s data objects defined so far.\n",
        b, a, 100.0 * ok / total, 100.0 * okb / bytes, pend + pp, walls, none, nunit - withsrc, nunit, g);
    snprintf(rs, sizeof rs, "Today %s matches rest on `config/uninit/`, %s on `config/helper-regs.tsv`, and %s are provisional.\n",
        argv[8], argv[9], word(atoi(argv[10])));

    char *rm = rd(argv[1], &n); char *out = malloc(n + 16384); out[0] = 0;
    const char *names[] = { "status", "rest" }; const char *txt[] = { m, rs };
    char *cur = rm;
    for (int k = 0; k < 2; k++) {
        char bg[80], en[80]; snprintf(bg, sizeof bg, "<!-- figures:begin %s -->", names[k]); snprintf(en, sizeof en, "<!-- figures:end %s -->", names[k]);
        char *s = strstr(cur, bg), *e2 = s ? strstr(s, en) : NULL;
        if (!s || !e2) { fprintf(stderr, "figures: markers for '%s' missing in %s\n", names[k], argv[1]); return 1; }
        s += strlen(bg); strncat(out, cur, s - cur); strcat(out, "\n"); strcat(out, txt[k]); cur = e2;
    }
    strcat(out, cur);
    FILE *w = fopen(argv[1], "wb"); if (!w) { perror(argv[1]); return 1; } fputs(out, w); fclose(w);
    printf("figures: %ld of %ld (%.2f%%), %ld bytes; %d of %d units; %ld parked\n", ok, total, 100.0 * ok / total, okb, withsrc, nunit, wtot);
    return 0;
}
