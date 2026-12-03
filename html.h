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

#ifndef _HTML_H
#define _HTML_H

/* This is used for default documents. Usually you will not see this anyway. */
#define PAGE307 \
	"<html><head><title>307 temporary redirect</title>" \
	"</head><body>307 temporary redirect: " \
	"<a href=\"%s\">%s</a></body></html>\n"
#define PAGE404 \
	"<html><head><title>404 Not Found</title>" \
	"</head><body>404 Not Found: %s</body></html>\n"

/* status page */
#define CIRCLE_GREEN	"&#x1F7E2;"
#define CIRCLE_YELLOW	"&#x1F7E1;"
#define CIRCLE_ORANGE	"&#x1F7E0;"
#define CIRCLE_RED	"&#x1F534;"
#define CIRCLE_BLUE	"&#x1F535;"
#define CIRCLE_PURPLE	"&#x1F7E3;"

#define STATUS_HEAD \
	"<!DOCTYPE html><html lang=\"en\">" \
	"<head><title>pacredir status</title>" \
	"<meta http-equiv=\"content-type\" content=\"text/html; charset=UTF-8\">" \
	"<meta http-equiv=\"refresh\" content=\"30\">" \
	"<link rel=\"stylesheet\" type=\"text/css\" media=\"all\" href=\"style.css\">" \
	"<link rel=\"icon\" href=\"favicon.png\" type=\"image/png\">" \
	"</head>" \
	"<body onload=\"setTimeout(function() { document.getElementById('stale').style.display = 'block'; location.reload(); }, 60000);\">" \
	"<h1>pacredir status</h1>" \
	"<p>This is <code>pacredir</code> version <i>" VERSION "</i> running on <i>%s</i>.</p>" \
	"<p id=\"stale\" style=\"display: none;\">&#x26A0;&#xfe0f; <b>Warning</b>: " \
	"Refresh failed, you see stale data. Please reload manually!</p>" \
	"<p>&#x2139;&#xfe0f; Visit <a href=\"" WEBURL "\">" WEBSITE " &#x2197;&#xfe0f;</a> for documentation.</p>" \
	"<table>" \
	"<tr><td>Distribution:</td><td><b>" ID "</b></td></tr>" \
	"<tr><td>Architecture:</td><td><b>" ARCH "</b></td></tr>" \
	"<tr><td>Redirects:</td><td><b>%d</b></td></tr>" \
	"<tr><td>Savings:</td><td><b>%sB</b></td></tr>" \
	"<tr><td>Not found:</td><td><b>%d</b></td></tr>" \
	"<tr><td>Over all:</td><td>%s</td></tr>" \
	"</table>"

#define STATUS_INT_HEAD \
	"<h2 id=\"interfaces\"><a href=\"#interfaces\">Interfaces</a></h2>" \
	"<table><tr>" \
	"<th>interface</th>" \
	"<th colspan=2>ignore</th>" \
	"<th colspan=2>state</th>" \
	"<th>link</th></tr>"
#define STATUS_INT_ONE \
	"<tr class=\"%s\">" \
	"<td>%s</td>" \
	"<td>%s</td><td>%s</td>" \
	"<td>%s</td><td>%s</td>" \
	"<td>%d</td></tr>"
#define STATUS_INT_ONE_NA \
	"<tr class=\"offline\">" \
	"<td>%s</td>" \
	"<td>%s</td><td>%s</td>" \
	"<td>" CIRCLE_BLUE "</td><td colspan=2>not available</td></tr>"
#define STATUS_INT_NONE \
	"<tr class=\"none\"><td colspan=6>(none)</td></tr>"
#define STATUS_INT_FOOT \
	"</table>"

#define STATUS_HOST_HEAD \
	"<h2 id=\"hosts\"><a href=\"#hosts\">Hosts</a></h2>" \
	"<table><tr>" \
	"<th>host</th>" \
	"<th>port</th>" \
	"<th colspan=2>state</th>" \
	"<th colspan=2>redir</th>" \
	"<th colspan=2>finds</th>" \
	"<th colspan=2>bad</th></tr>"
#define STATUS_HOST_ONE \
	"<tr class=\"%s\">" \
	"<td>%s</td>" \
	"<td>%d</td>" \
	"<td>%s</td><td>%s</td>" \
	"<td>%s</td><td>%d</td>" \
	"<td>%s</td><td>%d</td>" \
	"<td>%s</td><td>%d</td></tr>"
#define STATUS_HOST_NONE \
	"<tr class=\"none\"><td colspan=10>(none)</td></tr>"
#define STATUS_HOST_FOOT \
	"</table>"

#define STATUS_FOOT \
	"<p class=\"foot\">" PROGNAME " v" VERSION " (built: " __DATE__ ", " __TIME__ ")<br>" \
	"Copyright &copy; 2013-2026 Christian Hesse &lt;mail@eworm.de&gt;</p>" \
	"</body></html>\n"

#endif /* _HTML_H */
