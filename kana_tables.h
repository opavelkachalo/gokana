#ifndef KANA_TABLES_H_SENTRY
#define KANA_TABLES_H_SENTRY

typedef struct kana_ {
    char kana_name[4];
    char kana_row;
    char kana_str[7];
} kana;

extern const kana hiragana[];
extern const int hiragana_len;
extern const kana katakana[];
extern const int katakana_len;
extern const kana hiragana_combs[];
extern const int hiragana_combs_len;
extern const kana katakana_combs[];
extern const int katakana_combs_len;

#endif
