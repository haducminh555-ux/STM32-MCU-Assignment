/*
 * automaticfsm.h
 *
 *  Created on: 19 thg 11, 2026
 *      Author: Win
 */

#ifndef INC_AUTOMATICFSM_H_
#define INC_AUTOMATICFSM_H_

void startNormal(void);       /* khoi dong chu ky moi va task 1 giay (khoi dong / mode 6 -> 1) */
void stopNormal(void);        /* xoa task 1 giay (goi khi roi mode 1) */
void fsm_automatic_run(void); /* TASK scheduler, chu ky 1 giay: dem lui + doi mau den */

#endif /* INC_AUTOMATICFSM_H_ */
