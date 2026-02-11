#!/bin/sh
echo "Calculator (type 'quit' to exit)"
echo "Supports: + - * / % ** ! sin cos tan sqrt abs log exp pi e"
echo ""
while true; do
    printf "> "
    read -r expr || break
    [ "$expr" = "quit" ] && break
    [ -z "$expr" ] && continue
    calc "$expr"
done
