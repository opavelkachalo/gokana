#include <stdio.h>

struct kana {
    char kana_name[5];
    char kana_str[4];
};

struct kana hiragana[] = {
    { "a",  { 0xe3, 0x81, 0x82, 0 } },
    { "i",  { 0xe3, 0x81, 0x84, 0 } },
    { "u",  { 0xe3, 0x81, 0x86, 0 } },
    { "e",  { 0xe3, 0x81, 0x88, 0 } },
    { "o",  { 0xe3, 0x81, 0x8a, 0 } },
    { "ka", { 0xe3, 0x81, 0x8c, 0 } },
};

int main()
{
    return 0;
}
