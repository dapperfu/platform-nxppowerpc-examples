/*
 * booke.c
 *
 */

int booke_cnt(void)
{
	volatile int counter;

	/* Loop for a while */
	for(counter = 0; counter < 100; counter++)
		{}

	return counter;
}
