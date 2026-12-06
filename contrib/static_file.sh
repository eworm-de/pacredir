#!/bin/sh

set -e

NAME="${1}"
SHORT="${NAME%.*}"
EXT="${NAME#*.}"
SHA1="$(sha1sum "${1}" | cut -d' ' -f1)"
SIZE="$(stat --format='%s' "${1}")"

cat <<-EOF
	#ifndef ${SHORT^^}_H
	#define ${SHORT^^}_H
	#include "static_file.h"
	
	static_file ${SHORT} = {
	  .name = "${NAME}",
	  .date = "${DATE}",
	  .mime = MIME_${EXT^^},
	  .sha1 = "${SHA1}",
	  .size = ${SIZE},
	  .content = {
	EOF
od -t x1 -A n -v < "${1}" | \
	sed -e 's/^/    /' \
	    -e 's/\([0-9a-f]\{2\}\)/0x\1,/g'
cat <<-EOF
	  }
	};
	#endif
	EOF
