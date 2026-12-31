Constants that BTD5's headers define with `static const`, so every file that includes the header gets its own copy and a
start-up function that fills them. Values, order and sizes come from those start-up functions. The names are ours.

A source includes these headers first, in the order that its start-up function shows (see ../startup.txt).
