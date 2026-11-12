// Shared by every NVG config (<Role>\NVG)

// No goggle overlay or ACE night vision border
#define NO_OVERLAY \
    modelOptics = ""; \
    ace_nightvision_border = ""

// Night vision and thermal (white hot only) on every NVG
#define NVG_THERMAL \
    visionMode[] = {"Normal", "NVG", "TI"}; \
    thermalMode[] = {0}
