/* The project's pool: 8 blocks, each large enough for one packet of 26 bytes with its queue link and length.
 * 32 bytes on the Cortex-M0+ (4-byte pointers); 40 on a 64-bit PC, where the host harness runs the same code. */
#define POOL_BLOCKS     8u
#define POOL_BLOCK_SIZE ((sizeof(void *) == 4u) ? 32u : 40u)
