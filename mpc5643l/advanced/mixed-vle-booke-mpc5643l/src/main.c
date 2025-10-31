/*
 * main implementation: use this 'C' sample to create your own application
 *
 */

#include "derivative.h" /* include peripheral declarations */

extern void xcptn_xmpl(void);
extern int booke_cnt(void);

int main(void)
{
	volatile int counter = 0;
	
	xcptn_xmpl ();              /* Configure and Enable Interrupts */

	booke_cnt(); /* call BookE code */

	/* Loop forever */
	for(;;) {	   
	   	counter++;
	}
}
