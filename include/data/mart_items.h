#include "constants/items.h"
#include "generated/goods.h"
#include "generated/mart_decor_id.h"
#include "generated/mart_frontier_id.h"
#include "generated/mart_seal_id.h"
#include "generated/mart_specialties_id.h"
#include "generated/seals.h"

typedef struct {
    u16 itemID;
    u16 requiredBadges;
} PokeMartCommonItem;

const PokeMartCommonItem PokeMartCommonItems[] = {
    { ITEM_POKE_BALL, 0x1 },
    { ITEM_GREAT_BALL, 0x3 },
    { ITEM_ULTRA_BALL, 0x4 },
    { ITEM_POTION, 0x1 },
    { ITEM_SUPER_POTION, 0x2 },
    { ITEM_HYPER_POTION, 0x4 },
    { ITEM_MAX_POTION, 0x5 },
    { ITEM_FULL_RESTORE, 0x6 },
    { ITEM_REVIVE, 0x3 },
    { ITEM_ANTIDOTE, 0x1 },
    { ITEM_PARLYZ_HEAL, 0x1 },
    { ITEM_AWAKENING, 0x2 },
    { ITEM_BURN_HEAL, 0x2 },
    { ITEM_ICE_HEAL, 0x2 },
    { ITEM_FULL_HEAL, 0x4 },
    { ITEM_ESCAPE_ROPE, 0x2 },
    { ITEM_REPEL, 0x2 },
    { ITEM_SUPER_REPEL, 0x3 },
    { ITEM_MAX_REPEL, 0x4 }
};

const u16 JubilifeMartSpecialties[] = {
    ITEM_AIR_MAIL,
    ITEM_HEAL_BALL,
    SHOP_ITEM_END
};

const u16 OreburghMartSpecialties[] = {
    ITEM_TUNNEL_MAIL,
    ITEM_HEAL_BALL,
    ITEM_NET_BALL,
    SHOP_ITEM_END
};

const u16 FloaromaMartSpecialties[] = {
    ITEM_BLOOM_MAIL,
    ITEM_HEAL_BALL,
    ITEM_NET_BALL,
    ITEM_CHERI_BERRY,
    ITEM_CHESTO_BERRY,
    ITEM_PECHA_BERRY,
    ITEM_RAWST_BERRY,
    ITEM_ASPEAR_BERRY,
    ITEM_PERSIM_BERRY,
    ITEM_LUM_BERRY,
    SHOP_ITEM_END
};

const u16 EternaMartSpecialties[] = {
    ITEM_AIR_MAIL,
    ITEM_HEAL_BALL,
    ITEM_NET_BALL,
    ITEM_NEST_BALL,
    ITEM_FIRE_STONE,
    ITEM_WATER_STONE,
    ITEM_THUNDERSTONE,
    ITEM_LEAF_STONE,
    ITEM_MOON_STONE,
    ITEM_SUN_STONE,
    ITEM_SHINY_STONE,
    ITEM_DUSK_STONE,
    ITEM_DAWN_STONE,
    ITEM_KINGS_ROCK,
    ITEM_METAL_COAT,
    ITEM_DRAGON_SCALE,
    ITEM_UPGRADE,
    ITEM_DUBIOUS_DISC,
    ITEM_PROTECTOR,
    ITEM_ELECTIRIZER,
    ITEM_MAGMARIZER,
    ITEM_REAPER_CLOTH,
    ITEM_DEEPSEATOOTH,
    ITEM_DEEPSEASCALE,
    ITEM_NEVERMELTICE,
    SHOP_ITEM_END
};

const u16 EternaHerbShopStock[] = {
    ITEM_HEAL_POWDER,
    ITEM_ENERGYPOWDER,
    ITEM_ENERGY_ROOT,
    ITEM_REVIVAL_HERB,
    ITEM_OCCA_BERRY,
    ITEM_PASSHO_BERRY,
    ITEM_WACAN_BERRY,
    ITEM_RINDO_BERRY,
    ITEM_YACHE_BERRY,
    ITEM_CHOPLE_BERRY,
    ITEM_KEBIA_BERRY,
    ITEM_SHUCA_BERRY,
    ITEM_COBA_BERRY,
    ITEM_PAYAPA_BERRY,
    ITEM_TANGA_BERRY,
    ITEM_CHARTI_BERRY,
    ITEM_KASIB_BERRY,
    ITEM_HABAN_BERRY,
    ITEM_COLBUR_BERRY,
    ITEM_BABIRI_BERRY,
    ITEM_CHILAN_BERRY,
    SHOP_ITEM_END
};

const u16 HearthomeMartSpecialties[] = {
    ITEM_HEART_MAIL,
    ITEM_HEAL_BALL,
    ITEM_NET_BALL,
    ITEM_NEST_BALL,
    ITEM_LIECHI_BERRY,
    ITEM_GANLON_BERRY,
    ITEM_SALAC_BERRY,
    ITEM_PETAYA_BERRY,
    ITEM_APICOT_BERRY,
    ITEM_LANSAT_BERRY,
    ITEM_STARF_BERRY,
    ITEM_MICLE_BERRY,
    ITEM_CUSTAP_BERRY,
    SHOP_ITEM_END
};

const u16 SolaceonMartSpecialties[] = {
    ITEM_AIR_MAIL,
    ITEM_NET_BALL,
    ITEM_NEST_BALL,
    ITEM_DUSK_BALL,
    SHOP_ITEM_END
};

const u16 PastoriaMartSpecialties[] = {
    ITEM_AIR_MAIL,
    ITEM_NEST_BALL,
    ITEM_DUSK_BALL,
    ITEM_QUICK_BALL,
    SHOP_ITEM_END
};

const u16 VeilstoneDeptStoreStock_1F_RIGHT[] = {
    ITEM_POTION,
    ITEM_SUPER_POTION,
    ITEM_HYPER_POTION,
    ITEM_MAX_POTION,
    ITEM_REVIVE,
    ITEM_ANTIDOTE,
    ITEM_PARLYZ_HEAL,
    ITEM_BURN_HEAL,
    ITEM_ICE_HEAL,
    ITEM_AWAKENING,
    ITEM_FULL_HEAL,
    ITEM_POKE_BALL,
    ITEM_GREAT_BALL,
    ITEM_ULTRA_BALL,
    ITEM_ESCAPE_ROPE,
    ITEM_POKE_DOLL,
    ITEM_REPEL,
    ITEM_SUPER_REPEL,
    ITEM_MAX_REPEL,
    ITEM_GRASS_MAIL,
    ITEM_FLAME_MAIL,
    ITEM_BUBBLE_MAIL,
    ITEM_SPACE_MAIL,
    SHOP_ITEM_END
};

const u16 VeilstoneDeptStoreStock_1F_LEFT[] = {
    ITEM_SILK_SCARF,
    ITEM_CHARCOAL,
    ITEM_MYSTIC_WATER,
    ITEM_MAGNET,
    ITEM_MIRACLE_SEED,
    ITEM_NEVERMELTICE,
    ITEM_BLACK_BELT,
    ITEM_POISON_BARB,
    ITEM_SOFT_SAND,
    ITEM_SHARP_BEAK,
    ITEM_TWISTEDSPOON,
    ITEM_SILVERPOWDER,
    ITEM_HARD_STONE,
    ITEM_SPELL_TAG,
    ITEM_DRAGON_FANG,
    ITEM_BLACKGLASSES,
    ITEM_METAL_COAT,
    SHOP_ITEM_END
};

const u16 VeilstoneDeptStoreStock_2F_UP[] = {
    ITEM_LEFTOVERS,
    ITEM_BLACK_SLUDGE,
    ITEM_SHELL_BELL,
    ITEM_BIG_ROOT,
    ITEM_LIFE_ORB,
    ITEM_EXPERT_BELT,
    ITEM_MUSCLE_BAND,
    ITEM_WISE_GLASSES,
    ITEM_CHOICE_BAND,
    ITEM_CHOICE_SPECS,
    ITEM_CHOICE_SCARF,
    ITEM_FOCUS_SASH,
    ITEM_FOCUS_BAND,
    ITEM_QUICK_CLAW,
    ITEM_SCOPE_LENS,
    ITEM_RAZOR_CLAW,
    ITEM_KINGS_ROCK,
    ITEM_RAZOR_FANG,
    ITEM_WIDE_LENS,
    ITEM_ZOOM_LENS,
    ITEM_BRIGHTPOWDER,
    ITEM_METRONOME,
    ITEM_POWER_HERB,
    ITEM_WHITE_HERB,
    ITEM_MENTAL_HERB,
    ITEM_FLAME_ORB,
    ITEM_TOXIC_ORB,
    ITEM_STICKY_BARB,
    ITEM_IRON_BALL,
    ITEM_LAGGING_TAIL,
    ITEM_DESTINY_KNOT,
    ITEM_SHED_SHELL,
    ITEM_GRIP_CLAW,
    ITEM_LIGHT_CLAY,
    ITEM_HEAT_ROCK,
    ITEM_DAMP_ROCK,
    ITEM_SMOOTH_ROCK,
    ITEM_ICY_ROCK,
    SHOP_ITEM_END
};

const u16 VeilstoneDeptStoreStock_2F_MID[] = {
    ITEM_PROTEIN,
    ITEM_IRON,
    ITEM_CALCIUM,
    ITEM_ZINC,
    ITEM_CARBOS,
    ITEM_HP_UP,
    SHOP_ITEM_END
};

const u16 VeilstoneDeptStoreStock_3F_UP[] = {
    ITEM_TM83,
    ITEM_TM17,
    ITEM_TM54,
    ITEM_TM20,
    ITEM_TM33,
    ITEM_TM16,
    ITEM_TM70,
    SHOP_ITEM_END
};

const u16 VeilstoneDeptStoreStock_3F_DOWN[] = {
    ITEM_TM38,
    ITEM_TM25,
    ITEM_TM14,
    ITEM_TM22,
    ITEM_TM52,
    ITEM_TM15,
    SHOP_ITEM_END
};

const u16 CelesticMartSpecialties[] = {
    ITEM_AIR_MAIL,
    ITEM_DUSK_BALL,
    ITEM_QUICK_BALL,
    ITEM_TIMER_BALL,
    SHOP_ITEM_END
};

const u16 SnowpointMartSpecialties[] = {
    ITEM_SNOW_MAIL,
    ITEM_DUSK_BALL,
    ITEM_QUICK_BALL,
    ITEM_TIMER_BALL,
    SHOP_ITEM_END
};

const u16 CanalaveMartSpecialties[] = {
    ITEM_AIR_MAIL,
    ITEM_QUICK_BALL,
    ITEM_TIMER_BALL,
    ITEM_REPEAT_BALL,
    ITEM_HELIX_FOSSIL,
    ITEM_DOME_FOSSIL,
    ITEM_OLD_AMBER,
    ITEM_ROOT_FOSSIL,
    ITEM_CLAW_FOSSIL,
    ITEM_SKULL_FOSSIL,
    ITEM_ARMOR_FOSSIL,
    SHOP_ITEM_END
};

const u16 SunyshoreMartSpecialties[] = {
    ITEM_STEEL_MAIL,
    ITEM_LUXURY_BALL,
    ITEM_ODD_KEYSTONE,
    SHOP_ITEM_END
};

const u16 PokemonLeagueMartSpecialties[] = {
    ITEM_HEAL_BALL,
    ITEM_NET_BALL,
    ITEM_NEST_BALL,
    ITEM_DUSK_BALL,
    ITEM_QUICK_BALL,
    ITEM_TIMER_BALL,
    ITEM_REPEAT_BALL,
    ITEM_LUXURY_BALL,
    SHOP_ITEM_END
};

const u16 VeilstoneDeptStoreStock_B1F_DOWN_LEFT[] = {
    ITEM_FIGY_BERRY,
    ITEM_WIKI_BERRY,
    ITEM_MAGO_BERRY,
    ITEM_AGUAV_BERRY,
    ITEM_IAPAPA_BERRY,
    ITEM_JABOCA_BERRY,
    ITEM_ROWAP_BERRY,
    ITEM_ENIGMA_BERRY,
    ITEM_LEPPA_BERRY,
    SHOP_ITEM_END
};

const u16 *PokeMartSpecialties[] = {
    [MART_SPECIALTIES_ID_JUBILIFE] = JubilifeMartSpecialties,
    [MART_SPECIALTIES_ID_OREBURGH] = OreburghMartSpecialties,
    [MART_SPECIALTIES_ID_FLOAROMA] = FloaromaMartSpecialties,
    [MART_SPECIALTIES_ID_ETERNA_MART] = EternaMartSpecialties,
    [MART_SPECIALTIES_ID_ETERNA_HOUSE] = EternaHerbShopStock,
    [MART_SPECIALTIES_ID_HEARTHOME] = HearthomeMartSpecialties,
    [MART_SPECIALTIES_ID_SOLACEON] = SolaceonMartSpecialties,
    [MART_SPECIALTIES_ID_PASTORIA] = PastoriaMartSpecialties,
    [MART_SPECIALTIES_ID_VEILSTONE_1F_RIGHT] = VeilstoneDeptStoreStock_1F_RIGHT,
    [MART_SPECIALTIES_ID_VEILSTONE_1F_LEFT] = VeilstoneDeptStoreStock_1F_LEFT,
    [MART_SPECIALTIES_ID_VEILSTONE_2F_UP] = VeilstoneDeptStoreStock_2F_UP,
    [MART_SPECIALTIES_ID_VEILSTONE_2F_MID] = VeilstoneDeptStoreStock_2F_MID,
    [MART_SPECIALTIES_ID_VEILSTONE_3F_UP] = VeilstoneDeptStoreStock_3F_UP,
    [MART_SPECIALTIES_ID_VEILSTONE_3F_DOWN] = VeilstoneDeptStoreStock_3F_DOWN,
    [MART_SPECIALTIES_ID_CELESTIC] = CelesticMartSpecialties,
    [MART_SPECIALTIES_ID_SNOWPOINT] = SnowpointMartSpecialties,
    [MART_SPECIALTIES_ID_CANALAVE] = CanalaveMartSpecialties,
    [MART_SPECIALTIES_ID_SUNYSHORE] = SunyshoreMartSpecialties,
    [MART_SPECIALTIES_ID_POKEMON_LEAGUE] = PokemonLeagueMartSpecialties,
    [MART_SPECIALTIES_ID_VEILSTONE_B1F] = VeilstoneDeptStoreStock_B1F_DOWN_LEFT
};

const u16 VeilstoneDeptStoreStock_4F_UP[] = {
    UG_GOOD_YELLOW_CUSHION,
    UG_GOOD_CUPBOARD,
    UG_GOOD_TV,
    UG_GOOD_REFRIGERATOR,
    UG_GOOD_PRETTY_SINK,
    SHOP_ITEM_END
};

const u16 VeilstoneDeptStoreStock_4F_DOWN[] = {
    UG_GOOD_MUNCHLAX_DOLL,
    UG_GOOD_BONSLY_DOLL,
    UG_GOOD_MIME_JR_DOLL,
    UG_GOOD_MANTYKE_DOLL,
    UG_GOOD_BUIZEL_DOLL,
    UG_GOOD_CHATOT_DOLL,
    SHOP_ITEM_END
};

const u16 *VeilstoneDeptStoreDecorationStocks[] = {
    [MART_DECOR_ID_VEILSTONE_4F_UP] = VeilstoneDeptStoreStock_4F_UP,
    [MART_DECOR_ID_VEILSTONE_4F_DOWN] = VeilstoneDeptStoreStock_4F_DOWN
};

const u16 SunyshoreMarketStockMonday[] = {
    HEART_SEAL_A,
    STAR_SEAL_B,
    FIRE_SEAL_A,
    SONG_SEAL_A,
    LINE_SEAL_C,
    ELE_SEAL_B,
    PARTY_SEAL_D,
    SHOP_ITEM_END
};

const u16 SunyshoreMarketStockTuesday[] = {
    HEART_SEAL_B,
    STAR_SEAL_C,
    FIRE_SEAL_B,
    FLORA_SEAL_A,
    SONG_SEAL_B,
    LINE_SEAL_D,
    ELE_SEAL_C,
    SHOP_ITEM_END
};

const u16 SunyshoreMarketStockWednesday[] = {
    HEART_SEAL_C,
    STAR_SEAL_D,
    FIRE_SEAL_C,
    FLORA_SEAL_B,
    SONG_SEAL_C,
    SMOKE_SEAL_A,
    ELE_SEAL_D,
    SHOP_ITEM_END
};

const u16 SunyshoreMarketStockThursday[] = {
    HEART_SEAL_D,
    FOAMY_SEAL_A,
    FIRE_SEAL_D,
    FLORA_SEAL_C,
    SONG_SEAL_D,
    STAR_SEAL_E,
    SMOKE_SEAL_B,
    SHOP_ITEM_END
};

const u16 SunyshoreMarketStockFriday[] = {
    FOAMY_SEAL_B,
    PARTY_SEAL_A,
    FLORA_SEAL_D,
    SONG_SEAL_E,
    HEART_SEAL_E,
    STAR_SEAL_F,
    SMOKE_SEAL_C,
    SHOP_ITEM_END
};

const u16 SunyshoreMarketStockSaturday[] = {
    FOAMY_SEAL_C,
    PARTY_SEAL_B,
    FLORA_SEAL_E,
    SONG_SEAL_F,
    HEART_SEAL_F,
    LINE_SEAL_A,
    SMOKE_SEAL_D,
    SHOP_ITEM_END
};

const u16 SunyshoreMarketStockSunday[] = {
    STAR_SEAL_A,
    SONG_SEAL_G,
    FOAMY_SEAL_D,
    FLORA_SEAL_F,
    LINE_SEAL_B,
    ELE_SEAL_A,
    PARTY_SEAL_C,
    SHOP_ITEM_END
};

const u16 *SunyshoreMarketDailyStocks[] = {
    [MART_SEAL_ID_SUNYSHORE_MONDAY] = SunyshoreMarketStockMonday,
    [MART_SEAL_ID_SUNYSHORE_TUESDAY] = SunyshoreMarketStockTuesday,
    [MART_SEAL_ID_SUNYSHORE_WEDNESDAY] = SunyshoreMarketStockWednesday,
    [MART_SEAL_ID_SUNYSHORE_THURSDAY] = SunyshoreMarketStockThursday,
    [MART_SEAL_ID_SUNYSHORE_FRIDAY] = SunyshoreMarketStockFriday,
    [MART_SEAL_ID_SUNYSHORE_SATURDAY] = SunyshoreMarketStockSaturday,
    [MART_SEAL_ID_SUNYSHORE_SUNDAY] = SunyshoreMarketStockSunday
};
