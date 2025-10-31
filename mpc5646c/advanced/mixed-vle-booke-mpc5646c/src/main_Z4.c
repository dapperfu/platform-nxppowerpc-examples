/*
 * main implementation: use this 'C' sample to create your own application
 *
 */

#include "derivative.h" /* include peripheral declarations */

extern void xcptn_xmpl(void);
extern int booke_cnt(void);

void hw_init(void)
{
#if defined(TURN_ON_CPU1)
    /* Start the second core */
#if defined(START_FROM_FLASH)
    SSCM.DPMBOOT.R = (unsigned long)0x180800;
#else
    SSCM.DPMBOOT.R = (unsigned long)0x40020000;
#endif /* defined(START_FROM_FLASH) */    
    SSCM.DPMKEY.R  = (unsigned long)0x00005AF0;
    SSCM.DPMKEY.R  = (unsigned long)0x0000A50F;
#endif	
}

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
