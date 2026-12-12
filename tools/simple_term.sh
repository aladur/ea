#!/usr/bin/bash
#
# Open a kitty terminal with
# * bright magenta command input
# * simple prompt
# * bash executes without config files

kitty -T Terminal --config kitty.conf -e bash --norc --noprofile -c '
  INPUTRC=/dev/null
  PS1="\[\e[95m\]\$ \[\e[95m\]"
  PROMPT_COMMAND="trap '\''printf \"\e[0m\"'\'' DEBUG"
  export PS1 INPUTRC PROMPT_COMMAND
  exec bash --norc --noprofile -i
'
