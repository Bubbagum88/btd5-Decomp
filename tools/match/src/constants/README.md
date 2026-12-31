Constants that BTD5's headers define with `static const`, so every file that includes the header gets its own copy and a
start-up function that fills them. Values, order and sizes come from those start-up functions. The names are ours.

A source includes these headers first, in the order that its start-up function shows (see ../startup.txt).

| Header | What |
|---|---|
| `log_channels.h` | names of the eight log channels |
| `pixel_formats.h` | names of the texture formats |
| `easing_names.h` | names of the easing curves |
| `empty_string.h` | one empty string |
| `shaders.h` | source texts of the built-in shaders (render files only) |
| `effect_names.h`, `sound_names.h`, `link_names.h`, `link_error.h`, `social_urls.h`, `encryption.h` | as named |
