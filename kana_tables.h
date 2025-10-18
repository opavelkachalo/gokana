#ifndef KANA_TABLES_H_SENTRY
#define KANA_TABLES_H_SENTRY

typedef struct kana_ {
    char kana_name[4];
    char kana_row;
    char kana_str[4];
} kana;

typedef struct kana_comb {
    char comb_name[4];
    char comb_row;
    char comb_str[7];
} kanacomb;

extern const kana hiragana[];
extern const int hiragana_len;
extern const kana katakana[];
extern const int katakana_len;
extern const kanacomb hiragana_combs[];
extern const int hiragana_combs_len;
extern const kanacomb katakana_combs[];
extern const int katakana_combs_len;

#endif
