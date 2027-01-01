/*
 * (C) 2013-2027 by Christian Hesse <mail@eworm.de>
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

/* define structs and functions */
#include "pacredir.h"

/*** write_log ***/
static int write_log(uint8_t show, uint8_t priority, const char *format, ...) {
	va_list args;
	char * message = NULL;
	size_t len = 0;
	FILE * stream;

	if (show == 0)
		return EXIT_SUCCESS;

	va_start(args, format);
	len = vsnprintf(NULL, 0, format, args) + 1;
	message = malloc(len);
	va_end(args);

	va_start(args, format);
	vsnprintf(message, len, format, args);
	va_end(args);

	/* send to systemd-journald */
	sd_journal_send("MESSAGE=%s", message,
		"SYSLOG_IDENTIFIER=" PROGNAME,
		"PRIORITY=%i", priority,
		NULL);

	if (systemd)
		goto free_return;

	switch (priority) {
		case LOG_WARNING:
		case LOG_ERR:
			stream = stderr;
			break;
		default:
			stream = stdout;
			break;
	}

	fprintf(stream, "%s\n", message);
	fflush(stream);

free_return:
	free(message);

	return EXIT_SUCCESS;
}

/*** human_readable_num ***/
static void human_readable_num(char * buffer, size_t len, const long number) {
	char units[] = "KMGTPE";
	char * unit = units;
	uint64_t powi = 1024;
	unsigned int precision = 2;


	if (number < 1024) {
		snprintf(buffer, len, "%ld", number);
		return;
	}

	for (;;) {
		if (number / 1024 < powi)
			break;

		if (unit[1] == '\0')
			break;

		powi *= 1024;
		++unit;
	}
	unit[1] = '\0';

	if (powi > 1) {
		unsigned int powj = 1;

		for (; precision > 0; precision--) {
			powj *= 10;
			if (number / powi < powj)
				break;
		} 
	}

	snprintf(buffer, len, "%.*f%s%s", precision,
		(double) number / powi, unit, *unit ? "i" : "");
        return;
}

/*** dump_state ***/
static void dump_state(void) {
	struct interfaces * interfaces_ptr = interfaces;
	struct hosts * hosts_ptr = hosts;
	struct timeval tv;
	char savings[HUMAN_READABLE_MAX];

	/* initialize struct timeval */
	gettimeofday(&tv, NULL);

	write_log(1, LOG_INFO, "Interfaces:");
	if (interfaces_ptr->interface == NULL)
		write_log(1, LOG_INFO, " (none)");
	while (interfaces_ptr->interface != NULL) {
		uint8_t not_avail = !interfaces_ptr->up || !interfaces_ptr->running || interfaces_ptr->ignore;
		const char * state = (interfaces_ptr->up ? (interfaces_ptr->running ? "running" : "up") : "down");

		if (interfaces_ptr->ifindex > 0)
			write_log(1, LOG_INFO, " -> %s%s%s (ignore: %s, state: %s, link: %d)",
				not_avail ? "[" : "", interfaces_ptr->interface, not_avail ? "]" : "",
				interfaces_ptr->ignore ? "yes" : "no", state, interfaces_ptr->ifindex);
		else
			write_log(1, LOG_INFO, " -> %s%s%s (ignore: %s, state: %s, N/A)",
				not_avail ? "[" : "", interfaces_ptr->interface, not_avail ? "]" : "",
				interfaces_ptr->ignore ? "yes" : "no", state);

		interfaces_ptr = interfaces_ptr->next;
	}

	write_log(1, LOG_INFO, "Known hosts:");
	if (hosts_ptr->host == NULL)
		write_log(1, LOG_INFO, " (none)");
	while (hosts_ptr->host != NULL) {
		uint8_t not_avail = (hosts_ptr->mdns && !hosts_ptr->online) || (hosts_ptr->badcount &&
			(hosts_ptr->badtime + hosts_ptr->badcount * BADTIME) > tv.tv_sec) ? 1 : 0;

		write_log(1, LOG_INFO, " -> %s%s%s (%s, %s, port: %d, redir: %d, finds: %d, bad: %d)",
			not_avail ? "[" : "", hosts_ptr->host, not_avail ? "]" : "",
			hosts_ptr->mdns ? "mdns" : "static", hosts_ptr->online ? "online" : "offline",
			hosts_ptr->port, hosts_ptr->redir, hosts_ptr->finds, hosts_ptr->badcount);

		hosts_ptr = hosts_ptr->next;
	}

	human_readable_num(savings, sizeof(savings), content_length);
	write_log(1, LOG_NOTICE, "%d redirects (%sB savings), %d not found.",
		count_redirect, savings, count_not_found);
}

/*** sig_callback ***/
static void sig_callback(int signal) {
	write_log(1, LOG_NOTICE, "Received signal '%s', quitting.", strsignal(signal));

	quit++;
}

/*** sighup_callback ***/
static void sighup_callback(int signal) {
	write_log(1, LOG_NOTICE, "Received signal '%s', resetting bad counts, updating interfaces and hosts.",
		strsignal(signal));

	reset_hosts();
	update++;
}

/*** sigusr_callback ***/
static void sigusr_callback(int signal) {
	write_log(1, LOG_NOTICE, "Received signal '%s', dumping state.", strsignal(signal));

	dump_state();
}
