#include <stdio.h>
#include <stdlib.h>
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

static int str_cmp(const char *str1, const char *str2)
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
    switch(currarg) {
    case arg_kana:
        fprintf(stderr, "'-kana'");
        break;
    case arg_comb:
        fprintf(stderr, "'-comb'");
        break;
    case arg_row:
        fprintf(stderr, "'-row'");
        break;
    default:
        ;
    }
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
        if(str_cmp(argv[i], "-kana")) {
            if(currarg != arg_nothing)
                cmdl_missing_value(currarg);
            currarg = arg_kana;
        } else if(str_cmp(argv[i], "-comb")) {
            if(currarg != arg_nothing)
                cmdl_missing_value(currarg);
            currarg = arg_comb;
        } else if(str_cmp(argv[i], "-row")) {
            if(currarg != arg_nothing)
                cmdl_missing_value(currarg);
            currarg = arg_row;
        } else if(str_cmp(argv[i], "-help")) {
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
        "'vkgsztdnhbpmyrw'\n\n"
        "  -help\t\t\tdisplay this help and exit\n\n"
    );
    exit(0);
}

int main(int argc, char **argv)
{
    cmdopts opts = { 'b', 'b', "vkgsztdnhbpmyrw", 0 };
    parse_cmdline(argc, argv, &opts);
    if(opts.help)
        print_help_and_exit();
    return 0;
}
