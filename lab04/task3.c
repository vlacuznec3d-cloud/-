#include <stdio.h>
#include <stdint.h>
#include <windows.h>

uint16_t pack_packet(uint8_t version, uint8_t length, uint8_t crc);
void unpack_packet(uint16_t packet, uint8_t *version, uint8_t *length, uint8_t *crc);

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    uint8_t orig_ver = 11;
    uint8_t orig_len = 214;
    uint8_t orig_crc = 9;

    printf("Початкові дані -> Версія: %u, Довжина: %u, CRC: %u\n", orig_ver, orig_len, orig_crc);

    uint16_t packed = pack_packet(orig_ver, orig_len, orig_crc);
    printf("Запакований пакет -> HEX: 0x%04X (DEC: %u)\n", packed, packed);

    uint8_t unp_ver, unp_len, unp_crc;
    unpack_packet(packed, &unp_ver, &unp_len, &unp_crc);
    printf("Розпаковані дані -> Версія: %u, Довжина: %u, CRC: %u\n", unp_ver, unp_len, unp_crc);

    return 0;
}

uint16_t pack_packet(uint8_t version, uint8_t length, uint8_t crc) {
    uint16_t word = 0;
    word |= (uint16_t)(version & 0x0F);
    word |= (uint16_t)(length & 0xFF) << 4;
    word |= (uint16_t)(crc & 0x0F) << 12;
    return word;
}

void unpack_packet(uint16_t packet, uint8_t *version, uint8_t *length, uint8_t *crc) {
    *version = packet & 0x0F;
    *length = (packet >> 4) & 0xFF;
    *crc = (packet >> 12) & 0x0F;
}
