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

#ifndef _PACREDIR_H
#define _PACREDIR_H

#define _GNU_SOURCE

/* glibc headers */
#include <arpa/inet.h>
#include <assert.h>
#include <fnmatch.h>
#include <getopt.h>
#include <math.h>
#include <net/if.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>

/* syslog names */
#define SYSLOG_NAMES
#include <sys/syslog.h>

/* systemd headers */
#include <systemd/sd-bus.h>
#include <systemd/sd-daemon.h>
#include <systemd/sd-journal.h>

/* various headers needing linker options */
#include <curl/curl.h>
#include <iniparser/iniparser.h>
#include <microhttpd.h>
#include <pthread.h>

/* compile time configuration */
#include "config.h"
#include "html.h"
#include "version.h"

/* static files */
#include "favicon.h"
#include "script.h"
#include "style.h"

static_file *static_files[] = {
	&favicon,
	&script,
	&style,
	NULL
};

typedef enum {
	FILE_INVALID	= 0,
	FILE_DB		= 1,
	FILE_PKG	= 2
} file_type;

#define DNS_CLASS_IN 1U
#define DNS_TYPE_PTR 12U

#define DNS_SRV_TXT_MATCH_ARCH	 (1 << 0)
#define DNS_SRV_TXT_MATCH_ID	 (1 << 1)
#define DNS_SRV_TXT_MATCH_ALL	((1 << 2) - 1)

#define SD_RESOLVED_NO_SYNTHESIZE	(UINT64_C(1) << 11)
#define SD_RESOLVED_NO_ZONE		(UINT64_C(1) << 13)

#define HUMAN_READABLE_MAX	32

#define PROGNAME	"pacredir"

/* hosts */
struct hosts {
	/* host name */
	char * host;

	/*  /\   Every now and then I think about adding ip addresses here. We have
	   /\7\  these from mDNS query anyway, but: pacman has to succeed with the
	  /_()_\ url we send it, so do roughly the same, including resolving. */

	/* network port */
	uint16_t port;
	/* true for hosts from mDNS (vs. static) */
	uint8_t mdns;
	/* true if host/service is online */
	uint8_t online;
	/* intermediate state while querying mDNS */
	uint8_t present;
	/* unix timestamp of last bad request */
	__time_t badtime;
	/* count the number of bad requests */
	unsigned int badcount;
	/* count finds */
	unsigned int finds;
	/* count redirects */
	unsigned int redir;
	/* pointer to next struct element */
	struct hosts * next;
};

/* interfaces */
struct interfaces {
	/* interface name */
	char * interface;
	/* interface index */
	unsigned int ifindex;
	/* administrative state */
	uint8_t up;
	/* operational state */
	uint8_t running;
	/* ignore */
	uint8_t ignore;
	/* pointer to next struct element */
	struct interfaces * next;
};

/* ignore patterns for interfaces */
struct patterns {
	/* pattern */
	char * pattern;
	/* pointer to next struct element */
	struct patterns * next;
};

/* request */
struct request {
	/* host infos */
	struct hosts * host;
	/* url */
	char * url;
	/* HTTP status code */
	long http_code;
	/* total connection time */
	double time_total;
	/* last modified timestamp */
	long last_modified;
	/* content length */
	long content_length;
	/* curl handle */
	CURL *curl;
	/* curl error buffer */
	char errbuf[CURL_ERROR_SIZE];
};

/* from pacredir-dns-sd.c */
/* get_name */
static size_t get_name(const uint8_t* rr_ptr, char* name);
/* process_reply_record */
static char* process_reply_record(const void *rr, size_t sz);
/* update_hosts */
static void update_hosts(void);
/* update_hosts_on_interface */
static void update_hosts_on_interface(sd_bus *bus, const unsigned int if_index, const char *if_name);

/* from pacredir-general.c */
/* write_log */
static int write_log(uint8_t show, uint8_t priority, const char *format, ...);
/* human_readable_num */
static void human_readable_num(char * buffer, size_t len, const long number);
/* dump state */
static void dump_state(void);
/* sig_callback */
static void sig_callback(int signal);
/* sighup_callback */
static void sighup_callback(int signal);
/* sigusr_callback */
static void sigusr_callback(int signal);

/* from pacredir-hosts.c */
/* add_host */
static struct hosts * add_host(const char * host, const uint16_t port, const uint8_t mdns);
/* reset_hosts */
static void reset_hosts(void);
/* free_hosts */
static void free_hosts(void);

/* from pacredir-interfaces.c */
/* add_interface */
static struct interfaces * add_interface(const char * interface);
/* ignore_interface */
static struct interfaces * ignore_interface(const char * interface);
/* update_interface */
static struct interfaces * update_interface(const char * interface, const uint8_t up, const uint8_t running);
/* add_ignore_pattern */
static struct patterns * add_ignore_pattern(const char * pattern);
/* update_interfaces */
static void update_interfaces(void);
/* free_interfaces */
static void free_interfaces(void);
/* free_ignore_patterns */
static void free_ignore_patterns(void);

/* from pacredir-request.c */
/* get_url */
static char * get_url(const char * hostname, const uint16_t port, const file_type file_type, const char * uri);
/* find_best_redirect */
static struct request * find_best_redirect(const char * basename, const file_type file_type, time_t last_modified);

/* from pacredir-server.c */
/* append_string */
static char * append_string(char * string, const char *format, ...);
/* status_page */
static char * status_page(void);
/*** req_type ***/
static file_type req_type(const char * name);
/* ahc_echo */
static enum MHD_Result ahc_echo(void * cls,
		struct MHD_Connection * connection,
		const char * uri,
		const char * method,
		const char * version,
		const char * upload_data,
		size_t * upload_data_size,
		void ** ptr);

#endif /* _PACREDIR_H */
