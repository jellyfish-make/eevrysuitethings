#include <assert.h>
#include <string.h>

#include "engine.h"

int main(void)
{
    assert(strcmp(engine_version(), "0.1.0-skeleton") == 0);
    return 0;
}
