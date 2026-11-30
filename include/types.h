#ifndef TYPES_H
#define TYPES_H

/* User defined types */
typedef unsigned int uint;

/* Status will be used in fn. return type */
typedef enum    //To define the status of the function execution. It can be either success or failure.
{
    e_failure,
    e_success
} Status;

typedef enum    //To define the type of operation to be performed.
{
    e_encode,
    e_decode,
    e_unsupported
} OperationType;

#endif
