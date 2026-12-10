#pragma once
#include <cstdint>

// Standoff 2 IL2CPP Offsets (Örnek İskelet)
// NOT: Bu adresler oyun güncellendikçe değişir. Kendi dump'ınızla güncellemelisiniz.

namespace Offsets {
    // Oyunun ana modülünün (libil2cpp.so) başlangıç adresi
    uintptr_t il2cpp_base = 0;

    // Düşman oyuncuların listesinin tutulduğu adres (PlayerList)
    // Örnek: 0x1A2B3C4D gibi bir hex değeri
    uintptr_t entity_list = 0x0; 

    // Kamera matrisi (ESP için WorldToScreen hesaplamasında kullanılır)
    uintptr_t view_matrix = 0x0;

    // Yerel oyuncu (Kendi karakterimiz)
    uintptr_t local_player = 0x0;

    // Silah ateşleme fonksiyonu (TriggerBot için)
    uintptr_t fire_function = 0x0;

    // Oyuncu sağlığı (Health)
    uintptr_t player_health = 0x0;

    // Takım ID'si (Düşmanı arkadaştan ayırmak için)
    uintptr_t team_id = 0x0;
}
