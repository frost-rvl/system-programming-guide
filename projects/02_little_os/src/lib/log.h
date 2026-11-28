#ifndef LOG_H
#define LOG_H

#include "stdio.h"
enum { LOG_DEBUG, LOG_INFO, LOG_ERROR, LOG_RESET };

/* log_msg
 * Print log messages into a specific device
 *
 * device : the target device
 * type : the log type
 * msg : the messages to print
 * */
void log_msg(unsigned int type, const char *msg);

#endif // LOG_H
