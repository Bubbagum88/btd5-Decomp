Constants that the game's headers define with `static const`, so every file that includes the header gets its
own copy and a start-up function that fills them (`_GLOBAL__sub_I_<file>`). The values, their order and their
sizes come from those start-up functions. The header split comes from the order in which about 570 of them
fill the constants: groups that are always together are one header here. The names are ours.

A source lists these headers first, in the order that its start-up function shows.
