#ifndef IMAGE_SEQUENCE_H
#define IMAGE_SEQUENCE_H

/* Return the active slot, or -1 if neither image has a valid header.
 * Keep the ordering in sync with SDK app_find_old_img().
 */
static int image_active_slot(int id0, int id1)
{
	if (id0 < 0) return (id1 < 0) ? -1 : 1;
	if (id1 < 0) return 0;
	if (id0 == 0xff && id1 == 0) return 1;
	if (id1 == 0xff && id0 == 0) return 0;
	return (id0 > id1) ? 0 : 1;
}

static int image_next_id(int active_id)
{
	return (active_id + 1) & 0xff;
}

/* IDs of -1 denote invalid headers; active is inferred from headers only. */
static void image_log_selection(const char *phase, const int *addr, const int *id)
{
	int active = image_active_slot(id[0], id[1]);
	printk("[IMG] %s slot0: addr=%08x id=%d slot1: addr=%08x id=%d\n",
	       phase, addr[0], id[0], addr[1], id[1]);
	if (active < 0) {
		printk("[IMG] %s no valid header; first target=1 next_id=0\n", phase);
	} else {
		printk("[IMG] %s inferred_active=%d id=%d next_target=%d next_id=%d\n",
		       phase, active, id[active], active ^ 1, image_next_id(id[active]));
	}
}

#endif
