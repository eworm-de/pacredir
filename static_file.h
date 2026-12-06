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

#ifndef _STATIC_FILE_H
#define _STATIC_FILE_H

#define MIME_CSS "text/css"
#define MIME_JS  "text/javascript"
#define MIME_PNG "image/png"

typedef struct {
	char* name;
	char* date;
	char* mime;
	char* sha1;
	size_t size;
	char content[];
} static_file;

#endif
