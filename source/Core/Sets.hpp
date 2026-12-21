// Copyright 2026 Netxonica. All Rights Reserved.
#ifndef axiom_header_guard_core_sets
#define axiom_header_guard_core_sets
#ifdef __clang__
#pragma clang diagnostic ignored "-Wdollar-in-identifier-extension"
#endif

#define $axiom_whitespace '\t': case '\n': case '\v': case '\f': case '\r': case ' '

#define $axiom_uppercase 'A': case 'B': case 'C': case 'D': case 'E': case 'F': case 'G': case 'H'\
: case 'I': case 'J': case 'K': case 'L': case 'M': case 'N': case 'O': case 'P': case 'Q': case \
'R': case 'S': case 'T': case 'U': case 'V': case 'W': case 'X': case 'Y': case 'Z'

#define $axiom_lowercase 'a': case 'b': case 'c': case 'd': case 'e': case 'f': case 'g': case 'h'\
: case 'i': case 'j': case 'k': case 'l': case 'm': case 'n': case 'o': case 'p': case 'q': case \
'r': case 's': case 't': case 'u': case 'v': case 'w': case 'x': case 'y': case 'z'

#define $axiom_alpha $axiom_uppercase: case $axiom_lowercase

#define $axiom_digit_non_zero '1': case '2': case '3': case '4': case '5': case '6': case '7': \
case '8': case '9'

#define $axiom_digit '0': case $axiom_digit_non_zero

#define $axiom_alphanumeric $axiom_digit: case $axiom_alpha

#endif