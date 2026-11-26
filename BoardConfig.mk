#
# Copyright (C) 2014 The LineageOS Project
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#      http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#

PLATFORM_PATH := device/pantech/ef65
# Inherit from msm8974-common
-include device/pantech/msm8974-common/BoardConfigCommon.mk

# NFC
DEVICE_MANIFEST_FILE += device/pantech/msm8974-common/manifest-nfc-nci.xml

# Assert
TARGET_OTA_ASSERT_DEVICE := ef65,ef65s

# Bluetooth
BOARD_BLUETOOTH_BDROID_BUILDCFG_INCLUDE_DIR := $(PLATFORM_PATH)/bluetooth
QCOM_BT_USE_BTNV := false
QCOM_BT_READ_ADDR_FROM_PROP := false
BOARD_KERNEL_CMDLINE := $(filter-out androidboot.btmacaddr=00:00:00:00:00:00,$(BOARD_KERNEL_CMDLINE))
BOARD_SEPOLICY_DIRS += $(PLATFORM_PATH)/bluetooth/sepolicy

# Graphics
TARGET_DISABLE_POSTRENDER_CLEANUP := true

# Health
TARGET_HEALTH_CHARGING_CONTROL_SUPPORTS_TOGGLE := true
TARGET_HEALTH_CHARGING_CONTROL_SUPPORTS_BYPASS := false
TARGET_HEALTH_CHARGING_CONTROL_CHARGING_PATH := /sys/class/power_supply/battery/charging_enabled

# Kernel
TARGET_KERNEL_CONFIG := LineageOS_ef65_defconfig

# Properties
TARGET_SYSTEM_PROP += $(PLATFORM_PATH)/system.prop

# Filesystem
BOARD_USERDATAIMAGE_PARTITION_SIZE := 11536940544

# Init
TARGET_INIT_VENDOR_LIB := libinit_ef65
TARGET_RECOVERY_DEVICE_MODULES := libinit_ef65
