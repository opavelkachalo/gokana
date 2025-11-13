# gokana

![screenshot](screenshot.png)

**gokana** is a simple game for learning Japanese hiragana and katakana
alphabets in the Linux terminal. It prints a random letter and waits for a
user's answer in a loop until EOF (which you can emulate by pressing
Ctrl-D). By default **gokana** chooses letters from both hiragana and
katakana, but you can specify which alphabet and rows to use via the
command line options.

To build **gokana** you need to clone this repository and run `make
install` as a superuser. Also you'll need to set UTF-8 encoding in your
terminal to render Japanese characters correctly. You may also need to
configure a fallback font that supports Japanese characters. You can read
more
[here](https://wiki.archlinux.org/title/Font_configuration#Set_default_or_fallback_fonts).

## Usage
```
Usage: gokana [OPTIONS]

Options:
  -kana 'value'     choose which alphabet to use for regular letters. 'h'
                    for hiragana,'k' for katakana and 'b' for both.
                    default is 'b'

  -comb 'value'     choose which alphabet to use for kana combinations. 'h'
                    for hiragana, 'k' for katakana, 'b' for both and 'n' for
                    not using kana combinations.
                    default is 'b'

  -row  'value'     choose which rows from alphabets and combinations to
                    use. 'v' for vowels and 'k', 'g', 's', 'z', 't', 'd',
                    'n', 'h', 'b', 'p', 'm', 'y', 'r', 'w' for corresponding
                    rows. You can also combine these values into one string
                    to choose multiple rows.
                    default is 'vkgsztdnhbpmyrw' (all rows)

  -help             display this help and exit
```

## Examples

Choose characters from both hiragana and katakana and use kana
combinations:
```
$ gokana
```

Choose characters only from hiragana alphabet without any kana
combinations:
```
$ gokana -kana h -comb n
```

Choose characters only from katakana alphabet and katakana combinations
and use only "h", "b" and "p" rows:
```
$ gokana -kana k -comb k -row hbp
```

Choose only from kana combinations:
```
$ gokana -kana n -comb b
```
