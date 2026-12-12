#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

# Inherit from those products. Most specific first.
$(call inherit-product, $(SRC_TARGET_DIR)/product/core_64_bit_only.mk)
$(call inherit-product, $(SRC_TARGET_DIR)/product/full_base_telephony.mk)

# Inherit from roadstr device
$(call inherit-product, device/motorola/roadstr/device.mk)

# Inherit some common Lineage stuff.
$(call inherit-product, vendor/lineage/config/common_full_phone.mk)

PRODUCT_NAME := lineage_roadstr
PRODUCT_DEVICE := roadstr
PRODUCT_MANUFACTURER := motorola
PRODUCT_BRAND := motorola
PRODUCT_MODEL := motorola edge 70

PRODUCT_BUILD_PROP_OVERRIDES += \
    BuildDesc="roadstr_g-user 16 W1WRS36.39-115-4 edd95a-8ad0d release-keys" \
    BuildFingerprint=motorola/roadstr_g/roadstr:16/W1WRS36.39-115-4/edd95a-8ad0d:user/release-keys \
    DeviceName=roadstr \
    DeviceProduct=roadstr_g \
    SystemDevice=roadstr \
    SystemName=roadstr_g

PRODUCT_GMS_CLIENTID_BASE := android-motorola

# GMS (Google Mobile Services)
WITH_GMS := true

# Telephony
TARGET_SUPPORTS_GOOGLE_TELEPHONY := false

# Fingerprint
TARGET_CUSTOM_UDFPS := true

# Display Engines
USE_REALITY_ENGINE := true

# Rendering Optimizations
SURFACE_FLINGER_BOOST := true

# SurfaceFlinger Refresh Rates
$(call soong_config_set,surfaceflinger,frame_rate_category_high,120)
$(call soong_config_set,surfaceflinger,frame_rate_category_min,120)

# Private Keys Setup
-include vendor/lineage-priv/keys/keys.mk

TARGET_SUPPORTS_BLUR := true
WITH_PIXEL_LAUNCHER := false
