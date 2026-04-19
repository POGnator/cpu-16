# incrementor, port number
mvcr 1, 1
# start of string in memory
mvcr 2, 17
# null
mvcr 3, 0
# jump point
mvcr 4, c

# loop start

# increment
add 1, 2
mvrr 0, 2

# write to console
load 2
out 1, 0

# compare gp0 to null, jump if not equal
cmp 0, 3
jnz 0, 4

halt

# He
long 4865
# ll
long 6c6c
# o' '
long 6f20
# Wo
long 576f
# rl
long 726c
# d!
long 6421
# NULL
long 0000