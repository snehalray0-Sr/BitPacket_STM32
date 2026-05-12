#include <stdio.h>
#include <stdint.h>

/* * Bit-field Concept: The "Container"
 * This struct represents how we want the 32 bits to be organized.
 */
struct PacketFields {
    uint32_t crc        : 2;
    uint32_t status     : 1;
    uint32_t payload    : 12;
    uint32_t bat        : 3;
    uint32_t sensor     : 3;
    uint32_t longAddr   : 8;
    uint32_t shortAddr  : 2;
    uint32_t addrMode   : 1;
};

int main(void) {
    uint32_t rawPacket;
    struct PacketFields decodedData;

    printf("Enter the 32-bit packet value (Hex): ");
    if (scanf("%X", &rawPacket) != 1) {
        printf("Error: Invalid input.\n");
        return 1;
    }

    /* * CONCEPT: MANUAL BIT EXTRACTION FORMULA
     * Formula: (Data >> Starting Bit) & ((1 << Number of Bits) - 1)
     * * How it works:
     * 1. Shift the desired bits to the rightmost position.
     * 2. Create a "Mask" of 1s (e.g., for 3 bits, the mask is 111 in binary).
     * 3. AND the values to isolate the specific field.
     */

    decodedData.crc        = (rawPacket >> 0)  & ((1 << 2) - 1);
    decodedData.status     = (rawPacket >> 2)  & ((1 << 1) - 1);
    decodedData.payload    = (rawPacket >> 3)  & ((1 << 12) - 1);
    decodedData.bat        = (rawPacket >> 15) & ((1 << 3) - 1);
    decodedData.sensor     = (rawPacket >> 18) & ((1 << 3) - 1);
    decodedData.longAddr   = (rawPacket >> 21) & ((1 << 8) - 1);
    decodedData.shortAddr  = (rawPacket >> 29) & ((1 << 2) - 1);
    decodedData.addrMode   = (rawPacket >> 31) & ((1 << 1) - 1);

    // --- RESULTS OUTPUT ---
    printf("\n--- Full Packet Decoding Report ---\n");
    printf("CRC (2 bits)         : %#x\n", decodedData.crc);
    printf("Status (1 bit)       : %#x\n", decodedData.status);
    printf("Payload (12 bits)    : %#x\n", decodedData.payload);
    printf("Battery (3 bits)     : %#x\n", decodedData.bat);
    printf("Sensor (3 bits)      : %#x\n", decodedData.sensor);
    printf("Long Addr (8 bits)   : %#x\n", decodedData.longAddr);
    printf("Short Addr (2 bits)  : %#x\n", decodedData.shortAddr);
    printf("Addr Mode (1 bit)    : %#x\n", decodedData.addrMode);

    printf("\n-----------------------------------\n");
    printf("Memory Size of Struct: %zu bytes\n", sizeof(decodedData));

    return 0;
}
