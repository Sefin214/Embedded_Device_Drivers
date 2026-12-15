savedcmd_static_char.mod := printf '%s\n'   static_char.o | awk '!x[$$0]++ { print("./"$$0) }' > static_char.mod
