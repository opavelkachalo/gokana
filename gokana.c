#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>
#include "kana_tables.h"

typedef struct cmd_opts {
    char kana;
    char comb;
    char row[16];
    int help;
} cmdopts;

static int str_len(const char *str)
{
    const char *p;
    for(p = str; *p; p++)
        {}
    return p - str;
}

static int str_eql(const char *str1, const char *str2)
{
    const char *p1, *p2;
    p1 = str1;
    p2 = str2;
    for(;;) {
        if(*p1 != *p2)
            return 0;
        if(!*p1)
            break;
        p1++;
        p2++;
    }
    return 1;
}

static int str_contains(const char *str, char c)
{
    const char *p;
    for(p = str; *p; p++)
        if(*p == c)
            return 1;
    return 0;
}

static void str_copy(char *dest, const char *src)
{
    char *pd;
    const char *ps;
    pd = dest;
    ps = src;
    while(*ps) {
        *pd = *ps;
        pd++;
        ps++;
    }
    *pd = 0;
}

typedef enum arg_type { arg_nothing, arg_kana, arg_comb, arg_row } argtype;

static void cmdl_missing_value(argtype currarg)
{
    fprintf(stderr, "gokana: missing value for ");
    if(currarg == arg_kana)
        fprintf(stderr, "'-kana'");
    else if(currarg == arg_comb)
        fprintf(stderr, "'-comb'");
    else if(currarg == arg_row)
        fprintf(stderr, "'-row'");
    fprintf(stderr, " argument\n");
    fprintf(stderr, "Try 'gokana -help' for more information.\n");
    exit(1);
}

static void cmdl_unknown_arg(const char *arg)
{
    fprintf(stderr, "gokana: unknown argument '%s'\n", arg);
    fprintf(stderr, "Try 'gokana -help' for more information.\n");
    exit(2);
}

static void parse_kana_arg(const char *argval, cmdopts *opts)
{
    char c;
    c = argval[0];
    if(str_len(argval) != 1 || (c != 'h' && c != 'k' && c != 'b')) {
        fprintf(stderr, "gokana: incorrect value for '-kana' argument\n");
        fprintf(stderr, "Try 'gokana -help' for more information.\n");
        exit(3);
    }
    opts->kana = c;
}

static void parse_comb_arg(const char *argval, cmdopts *opts)
{
    char c;
    c = argval[0];
    if(str_len(argval) != 1 ||
        (c != 'h' && c != 'k' && c != 'b' && c != 'n'))
    {
        fprintf(stderr, "gokana: incorrect value for '-comb' argument\n");
        fprintf(stderr, "Try 'gokana -help' for more information.\n");
        exit(4);
    }
    opts->comb = c;
}

static int correct_row(char c)
{
    return (c == 'v' || c == 'k' || c == 'g' || c == 's' || c == 'z' ||
            c == 't' || c == 'd' || c == 'n' || c == 'h' || c == 'b' ||
            c == 'p' || c == 'm' || c == 'y' || c == 'r' || c == 'w');
}

static void parse_row_arg(const char *argval, cmdopts *opts)
{
    const char *parg;
    char *prow, row[sizeof(opts->row)] = "";
    if(str_len(argval) > sizeof(opts->row) - 1) {
        fprintf(stderr, "gokana: value for '-row' argument is too big\n");
        fprintf(stderr, "Try 'gokana -help' for more information.\n");
        exit(5);
    }
    prow = row;
    for(parg = argval; *parg; parg++) {
        if(!correct_row(*parg)) {
            fprintf(stderr, "gokana: incorrect value for '-row' argument\n");
            fprintf(stderr, "Try 'gokana -help' for more information.\n");
            exit(5);
        }
        if(!str_contains(row, *parg)) {
            *prow = *parg;
            prow++;
        }
    }
    *prow = 0;
    str_copy(opts->row, row);
}

static void parse_argvals(const char *argval, cmdopts *opts,
    argtype *currarg)
{
    switch(*currarg) {
    case arg_nothing:
        cmdl_unknown_arg(argval);
        break;
    case arg_kana:
        parse_kana_arg(argval, opts);
        break;
    case arg_comb:
        parse_comb_arg(argval, opts);
        break;
    case arg_row:
        parse_row_arg(argval, opts);
    }
    *currarg = arg_nothing;
}

static void parse_cmdline(int argc, char **argv, cmdopts *opts)
{
    int i;
    argtype currarg = arg_nothing;
    for(i = 1; i < argc; i++) {
        if(str_eql(argv[i], "-kana")) {
            if(currarg != arg_nothing)
                cmdl_missing_value(currarg);
            currarg = arg_kana;
        } else if(str_eql(argv[i], "-comb")) {
            if(currarg != arg_nothing)
                cmdl_missing_value(currarg);
            currarg = arg_comb;
        } else if(str_eql(argv[i], "-row")) {
            if(currarg != arg_nothing)
                cmdl_missing_value(currarg);
            currarg = arg_row;
        } else if(str_eql(argv[i], "-help")) {
            opts->help = 1;
            currarg = arg_nothing;
        } else {
            parse_argvals(argv[i], opts, &currarg);
        }
    }
    if(currarg != arg_nothing)
        cmdl_missing_value(currarg);
}

static void print_help_and_exit()
{
    printf(
        "Usage: gokana [OPTIONS]\nA simple game for learning japanese"
        " katakana and hiragana alphabets.\n\nOptions:\n"
        "  -kana 'value'\t\tchoose"
        " which alphabet to use for regular letters. 'h'\n\t\t\t"
        "for hiragana,'k' for katakana and 'b' for both."
        "\n\t\t\tdefault is 'b'\n\n"
        "  -comb 'value'\t\tchoose which alphabet to use for kana"
        " combinations. 'h'\n\t\t\tfor hiragana, 'k' for katakana, 'b' for"
        " both and 'n' for\n\t\t\tnot using kana combinations."
        "\n\t\t\tdefault is 'b'\n\n"
        "  -row  'value'\t\tchoose which rows from alphabets and"
        " combinations to\n\t\t\tuse. 'v' for vowels and 'k', 'g', 's',"
        " 'z', 't', 'd',\n\t\t\t'n', 'h', 'b', 'p', 'm', 'y', 'r', 'w' for"
        " corresponding\n\t\t\trows. You can also combine these values into"
        " one string\n\t\t\tto choose multiple rows.\n\t\t\tdefault is"
        " 'vkgsztdnhbpmyrw' (all rows)\n\n"
        "  -help\t\t\tdisplay this help and exit\n\n"
    );
    exit(0);
}

typedef struct kana_darr {
    int len;
    int capacity;
    kana *arr;
} kanadarr;

static void kanadarr_append(kanadarr *darr, kana val)
{
    if(darr->len == darr->capacity) {
        int i;
        kana *p;
        if(darr->capacity == 0)
            darr->capacity = 1;
        darr->capacity *= 2;
        p = malloc(sizeof(kana) * darr->capacity);
        for(i = 0; i < darr->len; i++)
            p[i] = darr->arr[i];
        free(darr->arr);
        darr->arr = p;
    }
    darr->arr[darr->len] = val;
    darr->len++;
}

static void kanadarr_copy(kanadarr *darr, const kana *arr, int arr_size,
    const cmdopts *opts)
{
    int i;
    for(i = 0; i < arr_size; i++) {
        if(str_contains(opts->row, arr[i].kana_row))
            kanadarr_append(darr, arr[i]);
    }
}

static void form_kana_darr(kanadarr *darr, const cmdopts *opts)
{
    if(opts->kana == 'h') {
        kanadarr_copy(darr, hiragana, hiragana_len, opts);
    } else if(opts->kana == 'k') {
        kanadarr_copy(darr, katakana, katakana_len, opts);
    } else if(opts->kana == 'b') {
        kanadarr_copy(darr, hiragana, hiragana_len, opts);
        kanadarr_copy(darr, katakana, katakana_len, opts);
    }
    if(opts->comb == 'h') {
        kanadarr_copy(darr, hiragana_combs, hiragana_combs_len, opts);
    } else if(opts->comb == 'k') {
        kanadarr_copy(darr, katakana_combs, katakana_combs_len, opts);
    } else if(opts->comb == 'b') {
        kanadarr_copy(darr, hiragana_combs, hiragana_combs_len, opts);
        kanadarr_copy(darr, katakana_combs, katakana_combs_len, opts);
    }
}

static int rand_idx(int len)
{
    return (int)((double)len*rand()/(RAND_MAX+1.0));
}

static volatile int cont_run = 1;

static void handler(int s)
{
    cont_run = 0;
}

static void run_game(const kanadarr *kanas)
{
    int c, i, idx, total, correct;
    kana cur;
    char ans[4] = "";
    idx = rand_idx(kanas->len);
    cur = kanas->arr[idx];
    printf("%s\n> ", cur.kana_str);
    total = 0;
    correct = 0;
    i = 0;
    while(1) {
        c = getchar();
        /* cont_run - global variable that can be changed
         * when program handles SIGINT */
        if(!cont_run || c == EOF)
            break;
        if(c == '\n') {
            ans[i] = 0;
            if(str_eql(cur.kana_name, ans)) {
                printf("\033[0;32mCorrect!\033[0m\n");
                correct++;
            } else
                printf("\033[0;31mIncorrect! Answer is %s\033[0m\n",
                        cur.kana_name);
            idx = rand_idx(kanas->len);
            cur = kanas->arr[idx];
            printf("%s\n> ", cur.kana_str);
            total++;
            i = 0;
            continue;
        }
        if(i < 3) {
            ans[i] = c;
            i++;
        } else if(i == 3) {
            ans[i] = 0;
        }
    }
    printf("\n\033[0;34mYour score: %d correct out of %d\033[0m\n",
            correct, total);
}

int main(int argc, char **argv)
{
    cmdopts opts = { 'b', 'b', "vkgsztdnhbpmyrw", 0 };
    kanadarr kanas = { 0, 16, malloc(sizeof(kana) * 16) };

    struct sigaction act;
    act.sa_handler = handler;
    /* sa_flags explicitly set to 0 to override SA_RESTART
     * (which is set by default when using `signal` system call) */
    act.sa_flags = 0;
    sigaction(SIGINT, &act, NULL);

    parse_cmdline(argc, argv, &opts);
    if(opts.help)
        print_help_and_exit();
    srand(time(NULL));
    form_kana_darr(&kanas, &opts);
    run_game(&kanas);
    return 0;
}
