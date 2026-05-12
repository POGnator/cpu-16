# incrementor, port number
mvcr 1, 1
# start of string in memory
mvcr 2, :string
sub 1, 2
mvrr 0, 2
# null
mvcr 3, 0
# jump point
mvcr 4, :loop

:loop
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

:string
# He
long 0x4865
# ll
long 0x6c6c
# o' '
long 0x6f20
# Wo
long 0x576f
# rl
long 0x726c
# d!
long 0x6421
# NULL
long 0x0000
