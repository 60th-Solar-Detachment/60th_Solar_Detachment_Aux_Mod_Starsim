// Shared by every backpack config (<Role>\Backpack)

// Capacity (maximumLoad is in 0.1 lb units)
#define LOAD_50LB maximumLoad = 500
#define LOAD_150LB maximumLoad = 1500
#define LOAD_200LB maximumLoad = 2000

// RRI emergency beacon (ACE self-interaction). Ignored without RRI
#define RRI_BEACON rri_katarnOS_hasBeacon = 1

// TFAR long-range radio, same settings as the WPS long-range packs
#define TFAR_LR \
    tf_hasLRradio = 1; \
    tf_dialog = "JLTS_clone_lr_programmer_radio_dialog"; \
    tf_dialogUpdate = "call TFAR_fnc_updateLRDialogToChannel;"; \
    tf_encryptionCode = "tf_west_radio_code"; \
    tf_range = 35000; \
    tf_subtype = "digital_lr"
