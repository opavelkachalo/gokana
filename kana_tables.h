#ifndef KANA_TABLES_H_SENTRY
#define KANA_TABLES_H_SENTRY

struct kana {
    char kana_name[4], kana_str[4];
};

struct kana_comb {
    char comb_name[4], comb_str[7];
};

extern const struct kana hiragana[];
extern int hiragana_len;
extern const struct kana katakana[];
extern int katakana_len;
extern const struct kana_comb hiragana_combs[];
extern int hiragana_combs_len;
extern const struct kana_comb katakana_combs[];
extern int katakana_combs_len;

#endif
