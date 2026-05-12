#include <stdio.h>
#include <stdint.h>

// 1. The Union: This creates a single 4-byte "bucket" in memory.
// Every member inside this union starts at the EXACT same memory address.
union Packet
{
    uint32_t packetValue; // View #1: The raw 32-bit integer (The whole bucket)

    // View #2: A structured breakdown of those same 32 bits.
    struct
    {
        // The ':n' syntax defines a bit-field.
        // It tells the compiler to only use 'n' bits for that variable.
        uint32_t crc        :2;  // Bits 0 and 1
        uint32_t status     :1;  // Bit 2
        uint32_t payload    :12; // Bits 3 to 14
        uint32_t bat        :3;  // Bits 15 to 17
        uint32_t sensor     :3;  // Bits 18 to 20
        uint32_t longAddr   :8;  // Bits 21 to 28
        uint32_t shortAddr  :2;  // Bits 29 and 30
        uint32_t addrMode   :1;  // Bit 31 (The Most Significant Bit)

        // Total bits = 2+1+12+3+3+8+2+1 = 32 bits (Exactly 4 bytes)
    } packetFields;
};

int main(void)
{
    union Packet packet; // Create an instance of our union

    printf("Enter the 32bit packet value (Hex):");
    // We scan the value into packetValue.
    // This physically fills all 4 bytes of the union.
    scanf("%X", &packet.packetValue);

    /* Because of the Union's shared memory, the 'packetFields' struct
       is already filled! No manual shifting (>>) or masking (&) is needed.
    */

    printf("crc          :%#x\n", packet.packetFields.crc);
    printf("status       :%#x\n", packet.packetFields.status);
    printf("payload      :%#x\n", packet.packetFields.payload);
    printf("bat          :%#x\n", packet.packetFields.bat);
    printf("sensor       :%#x\n", packet.packetFields.sensor);
    printf("longAddr     :%#x\n", packet.packetFields.longAddr);
    printf("shortAddr    :%#x\n", packet.packetFields.shortAddr);
    printf("addrMode     :%#x\n", packet.packetFields.addrMode);

    // This confirms that the union only takes 4 bytes of RAM,
    // not the sum of all the individual variables.
    printf("Size of union is %u bytes\n", (unsigned int)sizeof(packet));

    return 0;
}
