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

/*** add_host ***/
static struct hosts * add_host(const char * host, const uint16_t port, const uint8_t mdns) {
	struct hosts * hosts_ptr = hosts, * previous = NULL, * new;

	while (hosts_ptr->host != NULL) {
		int cmp = strcmp(hosts_ptr->host, host);

		/* skip to next */
		if (cmp < 0) {
			previous = hosts_ptr;
			hosts_ptr = hosts_ptr->next;
			continue;
		}

		/* host already exists */
		if (cmp == 0) {
			/* ... but with different port */
			if (hosts_ptr->port != port) {
				previous = hosts_ptr;
				hosts_ptr = hosts_ptr->next;
				continue;
			}

			if (hosts_ptr->online < 1)
				write_log(verbose, LOG_NOTICE, "Marking host %s online", host);
			goto update;
		}

		/* insert before, or first */
		if (cmp > 0) {
			if ((new = malloc(sizeof(struct hosts))) == NULL)
				return NULL;

			new->next = hosts_ptr;

			/* first! */
			if (hosts_ptr == hosts) {
				hosts_ptr = hosts = new;
				goto new;
			}

			/* before, but not first */
			hosts_ptr = previous->next = new;
			goto new;
		}
	}

	/* append at the end */
	if ((new = malloc(sizeof(struct hosts))) == NULL)
		return NULL;

	new->host = NULL;
	new->next = NULL;
	hosts_ptr->next = new;

new:
	/* host not found, adding a new one */
	write_log(verbose, mdns ? LOG_NOTICE : LOG_INFO, "Adding host %s with port %d", host, port);

	hosts_ptr->host = strdup(host);
	hosts_ptr->port = port;
	hosts_ptr->mdns = mdns;
	hosts_ptr->badtime = 0;
	hosts_ptr->badcount = 0;
	hosts_ptr->finds = 0;
	hosts_ptr->redir = 0;
	pthread_mutex_init(&hosts_ptr->lock, NULL);

update:
	hosts_ptr->online = 1;
	hosts_ptr->present = 1;

	return hosts_ptr;
}

/*** reset_hosts ***/
static void reset_hosts(void) {
	struct hosts * hosts_ptr = hosts;

	while (hosts_ptr->host != NULL) {
		hosts_ptr->badtime = 0;
		hosts_ptr->badcount = 0;
		hosts_ptr = hosts_ptr->next;
	}
}

/*** free_hosts ***/
static void free_hosts(void) {
	struct hosts * previous;

	while (hosts->host != NULL) {
		previous = hosts;
		hosts = hosts->next;
		free(previous->host);
		pthread_mutex_destroy(&previous->lock);
		free(previous);
	}
	free(hosts);
	hosts = NULL;
}
