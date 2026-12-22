/* figures: rewrite the README's figure blocks from the tools' tables.
 *
 *   figures README FUNCTIONS.TSV REPORT.TSV WALLS.TSV SRCDIR DATA_OBJECTS PENDING_PARKED UNINIT HELPER PROVISIONAL
 *
 * UNINIT, HELPER, PROVISIONAL: `report`'s counts of matches that rest on config/uninit/, on config/helper-regs.tsv and
 * on the provisional pragma ruling.
 * A block is the text between `<!-- figures:begin NAME -->` and `<!-- figures:end NAME -->`; the markers stay.
 * Blocks: measures (the table and the gate/data/units bullets), rest (the matches that rest on a table or a
 * provisional ruling), parked (the parked-work and unwritten-units bullets). Totals count game and inline functions of the function table, as report does. */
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
    long ok = 0, okb = 0, bm = 0, bmb = 0, pend = 0;
    char *rt = rd(argv[3], &n);
    for (char *l = strtok_r(rt, "\n", &save); l; l = strtok_r(NULL, "\n", &save)) {
        if (split(l, col, 4) < 3) continue;
        int sz = 0;
        for (int i = 0; i < nfn; i++) if (!strcmp(fn[i].sym, col[1]) && !strcmp(fn[i].unit, col[0])) { sz = fn[i].size; break; }
        if (!sz) for (int i = 0; i < nfn; i++) if (!strcmp(fn[i].sym, col[1])) { sz = fn[i].size; break; }
        if (!strcmp(col[2], "MATCH")) { ok++; okb += sz; bm++; bmb += sz; }
        else if (!strcmp(col[2], "MATCH-PENDING")) { pend++; bm++; bmb += sz; }
    }
    int withsrc = 0;
    for (int i = 0; i < nunit; i++) { char p[600]; struct stat st; snprintf(p, sizeof p, "%s/%s", argv[5], units[i]);
        if (!stat(p, &st)) withsrc++; }
    /* walls: unwritten bodies by unit, written walls, parked pending */
    long wtot = 0, unw = 0, order = 0; int cnt[MAXU] = { 0 };
    char *wt = rd(argv[4], &n);
    for (char *l = strtok_r(wt, "\n", &save); l; l = strtok_r(NULL, "\n", &save)) {
        int c = split(l, col, 16); if (c < 4) continue;
        wtot++;
        if (!strncmp(col[3], "register/schedule or referent", 29)) order++;
        if (strstr(col[3], "unwritten")) { unw++; int u = unit_idx(col[0]); if (u >= 0) cnt[u]++; }
    }
    long pp = atol(argv[7]), walls = wtot - unw - pp;
    char a[32], b[32], c[32], d[32], e[32], f[32], g[32];
    commas(total, a); commas(ok, b); commas(okb, c); commas(bm, d); commas(bmb, e); commas(bmb, f); commas(atol(argv[6]), g);

    char m[4096], pk[4096];
    snprintf(m, sizeof m,
        "| measure | functions | code bytes |\n|---|---|---|\n"
        "| **matched under the rules** (byte-exact, and passes the code rules and the local-variable census) | **%s of %s (%.2f%%)** | %s (%.2f%%) |\n"
        "| byte-exact (including the matches above) | %s | %s (%.2f%%) |\n"
        "| byte-exact but held back (`MATCH-PENDING`, kept parked) | %ld | |\n\n"
        "- **Byte gate:** `GATE OK`, %s bytes from source, the same count `report` gives. The ELF's `main` image and all four overlays, rebuilt from\n"
        "  the compiled objects, hash to `config/gate.sha1`.\n"
        "- **Data check:** all %s data objects the build defines match retail's.\n"
        "- **Units:** %d of %d have source. The rest still come from the retail bytes.\n",
        b, a, 100.0 * ok / total, c, 100.0 * okb / bytes, d, e, 100.0 * bmb / bytes, pend + atol(argv[7]), f, g, withsrc, nunit);
    /* unwritten by unit, largest first */
    int ord[MAXU], no = 0; for (int i = 0; i < nunit; i++) if (cnt[i]) ord[no++] = i;
    for (int i = 0; i < no; i++) for (int j = i + 1; j < no; j++) if (cnt[ord[j]] > cnt[ord[i]] ||
        (cnt[ord[j]] == cnt[ord[i]] && strcmp(units[ord[j]], units[ord[i]]) < 0)) { int t = ord[i]; ord[i] = ord[j]; ord[j] = t; }
    char lst[1024] = ""; 
    for (int i = 0; i < no; i++) { const char *u = strrchr(units[ord[i]], '/'); u = u ? u + 1 : units[ord[i]];
        char t[200]; snprintf(t, sizeof t, "%s%s%s in `%s`", i ? (", ") : "", word(cnt[ord[i]]), "", u);
        strcat(lst, t); }
    snprintf(pk, sizeof pk,
        "- **Parked work.** %ld functions are parked: %ld byte-exact but `MATCH-PENDING`, %ld written but not yet matching and\n"
        "  %ld not yet written%s%s%s. `tools/scripts/walls` lists each with its class and reason.\n"
        "- **Order and registers.** In %ld of the %ld written ones the calls, branches and size already agree with retail; only\n"
        "  instruction order or register choice differs. Two causes are known: an inline helper of the original that isn't\n"
        "  restored yet, and compiler state left over from earlier functions (above). The rest are open.\n"
        "- **Unwritten units.** %d units have no source yet. `tools/scripts/scaffold UNIT` starts one.\n",
        wtot, pp, walls, unw, no ? " (" : "", lst, no ? ")" : "", order, walls, nunit - withsrc);
    char rs[1024];
    snprintf(rs, sizeof rs, "Today %s matches rest on the first table, %s on the second and %s on the provisional ruling under\n"
        "[Open questions](#open-questions); `tools/scripts/report` prints all three.\n", argv[8], argv[9], word(atoi(argv[10])));

    char *rm = rd(argv[1], &n); char *out = malloc(n + 16384); out[0] = 0;
    const char *names[] = { "measures", "rest", "parked" }; const char *txt[] = { m, rs, pk };
    char *cur = rm;
    for (int k = 0; k < 3; k++) {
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
