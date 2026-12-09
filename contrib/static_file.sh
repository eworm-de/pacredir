#!/bin/sh

# (C) 2013-2026 by Christian Hesse <mail@eworm.de>
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <https://www.gnu.org/licenses/>.

set -e

NAME="${1}"
SHORT="${NAME%.*}"
EXT="${NAME#*.}"
SHA1="$(sha1sum "${NAME}" | cut -d' ' -f1)"
SIZE="$(stat --format='%s' "${NAME}")"

cat <<-EOF
	/*
	 * (C) 2013-2026 by Christian Hesse <mail@eworm.de>
	 *
	 * This program is free software: you can redistribute it and/or modify
	 * it under the terms of the GNU General Public License as published by
	 * the Free Software Foundation, either version 3 of the License, or
	 * (at your option) any later version.
	 *
	 * This program is distributed in the hope that it will be useful,
	 * but WITHOUT ANY WARRANTY; without even the implied warranty of
	 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	 * GNU General Public License for more details.
	 *
	 * You should have received a copy of the GNU General Public License
	 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
	 *
	 */
	
	#ifndef ${SHORT^^}_H
	#define ${SHORT^^}_H
	#include "static_file.h"
	
	/*     /\     Warning: This file is temporary,
	 *    /\7\     generated at build time. Do *NOT*
	 *   /_()_\    edit, it will be overwritten.
	 */
	
	static_file ${SHORT} = {
	  .name = "${NAME}",
	  .date = "${DATE}",
	  .mime = MIME_${EXT^^},
	  .sha1 = "${SHA1}",
	  .size = ${SIZE},
	  .content = {
	$(od -t x1 -A n -v < "${NAME}" | \
		sed -e 's/^/    /' \
		    -e 's/\([0-9a-f]\{2\}\)/0x\1,/g')
	  }
	};
	#endif
	EOF
