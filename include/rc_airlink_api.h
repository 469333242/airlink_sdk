/*
 * 文件功能说明：定义可向RC应用仓库单独发布的空口SDK公开接口。
 */
#pragma once

#include <stddef.h>
#include <stdint.h>

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RC_AIRLINK_API_VERSION_MAJOR 1U
#define RC_AIRLINK_API_VERSION_MINOR 0U
#define RC_AIRLINK_API_VERSION_PATCH 0U
#define RC_AIRLINK_API_VERSION_VALUE \
    ((RC_AIRLINK_API_VERSION_MAJOR << 16U) | \
     (RC_AIRLINK_API_VERSION_MINOR << 8U) | \
     RC_AIRLINK_API_VERSION_PATCH)

#define RC_AIRLINK_CONTROL_DATA_LEN 13U
#define RC_AIRLINK_CONTROL_BODY_LEN 11U
#define RC_AIRLINK_FC_DATA_LEN 22U
#define RC_AIRLINK_BASE_DATA_MAX_LEN 1000U
#define RC_AIRLINK_FC_COUNT 5U
#define RC_AIRLINK_GROUP_ARCHIVE_COUNT 4U

#define RC_AIRLINK_CAPABILITY_SINGLE_MODE (1UL << 0U)
#define RC_AIRLINK_CAPABILITY_GROUP_MODE (1UL << 1U)
#define RC_AIRLINK_CAPABILITY_MULTI_GROUP (1UL << 2U)
#define RC_AIRLINK_CAPABILITY_TRAINER_MODE (1UL << 3U)
#define RC_AIRLINK_CAPABILITY_BASE_DATA (1UL << 4U)

typedef uint8_t rc_airlink_work_mode_t;
#define RC_AIRLINK_WORK_MODE_SINGLE 0U
#define RC_AIRLINK_WORK_MODE_GROUP 1U
#define RC_AIRLINK_WORK_MODE_TRAINER 2U

typedef uint8_t rc_airlink_role_t;
#define RC_AIRLINK_ROLE_NONE 0U
#define RC_AIRLINK_ROLE_GROUP_CREATOR 1U
#define RC_AIRLINK_ROLE_GROUP_MEMBER 2U
#define RC_AIRLINK_ROLE_TRAINER_STUDENT 3U
#define RC_AIRLINK_ROLE_TRAINER_INSTRUCTOR 4U

typedef uint8_t rc_airlink_pairing_target_t;
#define RC_AIRLINK_PAIRING_TARGET_RC 1U
#define RC_AIRLINK_PAIRING_TARGET_FC 2U
#define RC_AIRLINK_PAIRING_TARGET_BASE 3U

typedef uint8_t rc_airlink_pairing_state_t;
#define RC_AIRLINK_PAIRING_STATE_IDLE 0U
#define RC_AIRLINK_PAIRING_STATE_ENTERING 1U
#define RC_AIRLINK_PAIRING_STATE_DISCOVERING 2U
#define RC_AIRLINK_PAIRING_STATE_COLLECTING 3U
#define RC_AIRLINK_PAIRING_STATE_PREPARING 4U
#define RC_AIRLINK_PAIRING_STATE_COMMITTING 5U
#define RC_AIRLINK_PAIRING_STATE_VERIFYING 6U
#define RC_AIRLINK_PAIRING_STATE_SUCCEEDED 7U
#define RC_AIRLINK_PAIRING_STATE_FAILED 8U
#define RC_AIRLINK_PAIRING_STATE_CANCELED 9U

typedef uint8_t rc_airlink_pairing_error_t;
#define RC_AIRLINK_PAIRING_ERROR_NONE 0U
#define RC_AIRLINK_PAIRING_ERROR_INVALID_REQUEST 1U
#define RC_AIRLINK_PAIRING_ERROR_CHANNEL_SWITCH 2U
#define RC_AIRLINK_PAIRING_ERROR_TIMEOUT 3U
#define RC_AIRLINK_PAIRING_ERROR_MULTIPLE_RESPONDERS 4U
#define RC_AIRLINK_PAIRING_ERROR_FRAME_INVALID 5U
#define RC_AIRLINK_PAIRING_ERROR_IDENTITY_MISMATCH 6U
#define RC_AIRLINK_PAIRING_ERROR_NOT_READY 7U
#define RC_AIRLINK_PAIRING_ERROR_FLASH_PREPARE 8U
#define RC_AIRLINK_PAIRING_ERROR_FLASH_COMMIT 9U
#define RC_AIRLINK_PAIRING_ERROR_SEND_FAILED 10U
#define RC_AIRLINK_PAIRING_ERROR_CANCELED 11U

typedef uint8_t rc_airlink_group_state_t;
#define RC_AIRLINK_GROUP_STATE_IDLE 0U
#define RC_AIRLINK_GROUP_STATE_CREATED 1U
#define RC_AIRLINK_GROUP_STATE_OPEN 2U

typedef uint8_t rc_airlink_maintenance_operation_t;
#define RC_AIRLINK_MAINTENANCE_NONE 0U
#define RC_AIRLINK_MAINTENANCE_LEAVE 1U
#define RC_AIRLINK_MAINTENANCE_REMOVE_BASE 2U
#define RC_AIRLINK_MAINTENANCE_DISSOLVE 3U
#define RC_AIRLINK_MAINTENANCE_GROUP_SWITCH 4U

typedef uint8_t rc_airlink_maintenance_state_t;
#define RC_AIRLINK_MAINTENANCE_STATE_IDLE 0U
#define RC_AIRLINK_MAINTENANCE_STATE_REQUESTED 1U
#define RC_AIRLINK_MAINTENANCE_STATE_PREPARING 2U
#define RC_AIRLINK_MAINTENANCE_STATE_WAITING_PREPARE 3U
#define RC_AIRLINK_MAINTENANCE_STATE_COMMITTING 4U
#define RC_AIRLINK_MAINTENANCE_STATE_WAITING_COMMIT 5U
#define RC_AIRLINK_MAINTENANCE_STATE_WAITING_EFFECTIVE 6U
#define RC_AIRLINK_MAINTENANCE_STATE_SUCCEEDED 7U
#define RC_AIRLINK_MAINTENANCE_STATE_CANCELED 8U
#define RC_AIRLINK_MAINTENANCE_STATE_FAILED 9U

typedef uint8_t rc_airlink_trainer_state_t;
#define RC_AIRLINK_TRAINER_STATE_IDLE 0U
#define RC_AIRLINK_TRAINER_STATE_CREATED 1U
#define RC_AIRLINK_TRAINER_STATE_OPEN 2U
#define RC_AIRLINK_TRAINER_STATE_JOINED 3U

/* RC应用层可读取的空口运行摘要，不包含协议内部状态结构。 */
typedef struct {
    uint16_t structure_size;
    uint8_t local_node_id;
    uint8_t pair_index;
    uint16_t rc_id;
    uint16_t pairing_id;
    uint16_t creator_rc_id;
    uint16_t member_table_version;
    rc_airlink_work_mode_t work_mode;
    rc_airlink_role_t role;
    uint8_t network_joined;
    uint8_t control_available;
    uint8_t active_master_id;
    uint8_t operation_busy;

    rc_airlink_pairing_state_t pairing_state;
    rc_airlink_pairing_error_t pairing_error;
    rc_airlink_pairing_target_t pairing_target;
    uint8_t pairing_active;
    uint16_t pairing_peer_short_id;
    uint16_t pairing_transaction_id;
    uint32_t pairing_elapsed_ms;

    rc_airlink_group_state_t group_state;
    uint8_t group_valid;
    uint8_t group_open;
    uint8_t group_active_pair_mask;
    uint16_t group_id;
    uint16_t group_pin;
    uint8_t group_base_present;
    uint8_t reserved0;

    rc_airlink_maintenance_operation_t maintenance_operation;
    rc_airlink_maintenance_state_t maintenance_state;
    uint8_t maintenance_active;
    uint8_t reserved1;
    int32_t maintenance_error;

    rc_airlink_trainer_state_t trainer_state;
    uint8_t trainer_valid;
    uint8_t trainer_open;
    uint8_t trainer_instructor_present;
    uint16_t trainer_id;
    uint16_t trainer_pin;
} rc_airlink_status_t;

/* RC应用层可显示的群组档案摘要。 */
typedef struct {
    uint16_t structure_size;
    uint8_t slot;
    uint8_t pair_index;
    uint16_t group_id;
    uint16_t creator_rc_id;
    uint16_t member_table_version;
    rc_airlink_role_t role;
    uint8_t active;
    uint8_t fc_bound;
    uint8_t base_bound;
} rc_airlink_group_archive_t;

/* RC应用层取走BASE完整代时获得的元数据。 */
typedef struct {
    uint16_t structure_size;
    uint16_t generation;
    uint8_t member_table_version;
    uint8_t reserved0;
    uint32_t complete_age_ms;
} rc_airlink_base_metadata_t;

/* RC应用层调用统计，用于区分空口问题与上层调用问题。 */
typedef struct {
    uint16_t structure_size;
    uint16_t reserved0;
    uint32_t control_submit_success;
    uint32_t control_submit_failure;
    uint32_t fc_read_success[RC_AIRLINK_FC_COUNT];
    uint32_t fc_read_empty[RC_AIRLINK_FC_COUNT];
    uint32_t fc_read_failure[RC_AIRLINK_FC_COUNT];
    uint32_t base_take_success;
    uint32_t base_take_empty;
    uint32_t base_take_failure;
    uint32_t command_accept_count;
    uint32_t command_reject_count;
} rc_airlink_statistics_t;

/*
 * 功能说明：返回当前公开SDK接口版本。
 * 入参说明：无。
 * 返回值说明：高位至低位依次为主版本、次版本和修订版本。
 */
uint32_t rc_airlink_get_api_version(void);

/*
 * 功能说明：返回当前二进制库支持的功能位图。
 * 入参说明：无。
 * 返回值说明：返回RC_AIRLINK_CAPABILITY宏组合。
 */
uint32_t rc_airlink_get_capabilities(void);

/*
 * 功能说明：启动空口核心并初始化RC应用接口，只允许启动任务调用一次。
 * 入参说明：无。
 * 返回值说明：RC空口启动成功返回ESP_OK，配置为非RC或启动失败返回对应错误码。
 */
esp_err_t rc_airlink_initialize(void);

/*
 * 功能说明：提交最新十一字节RC控制正文，SDK自动在前两字节填入小端业务遥控器ID；普通RC使用本机ID，教练RC复用学员ID。
 * 入参说明：body为固定十一字节正文数组，调用后可立即复用原缓冲区。
 * 返回值说明：内部复制成功返回ESP_OK，否则返回对应错误码。
 */
esp_err_t rc_airlink_submit_control(
    const uint8_t body[RC_AIRLINK_CONTROL_BODY_LEN]);

/*
 * 功能说明：读取本机首次初始化时生成并保存的两字节遥控器ID。
 * 入参说明：out_rc_id返回遥控器ID，可直接用于界面显示。
 * 返回值说明：读取成功返回ESP_OK，SDK未初始化或参数为空返回对应错误码。
 */
esp_err_t rc_airlink_get_rc_id(uint16_t *out_rc_id);

/*
 * 功能说明：读取一至五位置FC的最新二十二字节数据。
 * 入参说明：pair_index为一至五，out_data返回数据，out_age_ms可传空指针。
 * 返回值说明：读取成功返回ESP_OK，尚无数据返回ESP_ERR_NOT_FOUND。
 */
esp_err_t rc_airlink_read_fc(
    uint8_t pair_index,
    uint8_t out_data[RC_AIRLINK_FC_DATA_LEN],
    uint32_t *out_age_ms);

/*
 * 功能说明：读取并移除最新完整BASE业务代。
 * 入参说明：out_data为输出缓冲区，capacity为容量，out_len和out_metadata返回结果。
 * 返回值说明：读取成功返回ESP_OK，尚无完整代返回ESP_ERR_NOT_FOUND。
 */
esp_err_t rc_airlink_take_base(
    uint8_t *out_data,
    size_t capacity,
    size_t *out_len,
    rc_airlink_base_metadata_t *out_metadata);

/*
 * 功能说明：读取RC界面和应用逻辑需要的空口状态摘要。
 * 入参说明：out_status返回公开状态结构。
 * 返回值说明：读取成功返回ESP_OK，否则返回对应错误码。
 */
esp_err_t rc_airlink_get_status(rc_airlink_status_t *out_status);

/*
 * 功能说明：读取四个RC群组档案摘要。
 * 入参说明：out_archives为四项数组，out_valid_mask按位返回有效槽位。
 * 返回值说明：扫描成功返回ESP_OK，否则返回对应错误码。
 */
esp_err_t rc_airlink_get_group_archives(
    rc_airlink_group_archive_t
        out_archives[RC_AIRLINK_GROUP_ARCHIVE_COUNT],
    uint8_t *out_valid_mask);

/*
 * 功能说明：读取公开接口调用统计。
 * 入参说明：out_statistics返回统计快照。
 * 返回值说明：读取成功返回ESP_OK，参数为空返回ESP_ERR_INVALID_ARG。
 */
esp_err_t rc_airlink_get_statistics(
    rc_airlink_statistics_t *out_statistics);

/*
 * 功能说明：发起或取消RC人工物理对码。
 * 入参说明：target为RC、FC或BASE，取消接口无入参。
 * 返回值说明：请求受理返回ESP_OK，否则返回对应错误码。
 */
esp_err_t rc_airlink_start_pairing(rc_airlink_pairing_target_t target);
esp_err_t rc_airlink_cancel_pairing(void);

/*
 * 功能说明：向RC应用层提供群组完整操作入口。
 * 入参说明：join的pin为四位PIN，switch和forget的slot为一至四，其余接口无入参。
 * 返回值说明：请求受理或已完成返回ESP_OK，否则返回对应错误码。
 */
esp_err_t rc_airlink_group_create(void);
esp_err_t rc_airlink_group_create_new(void);
esp_err_t rc_airlink_group_open(void);
esp_err_t rc_airlink_group_close(void);
esp_err_t rc_airlink_group_join(uint16_t pin);
esp_err_t rc_airlink_group_switch(uint8_t slot);
esp_err_t rc_airlink_group_leave(void);
esp_err_t rc_airlink_group_forget(uint8_t slot);
esp_err_t rc_airlink_group_remove_base(void);
esp_err_t rc_airlink_group_dissolve(void);

/*
 * 功能说明：向RC应用层提供教练网络完整操作入口。
 * 入参说明：join的pin为四位PIN，其余接口无入参。
 * 返回值说明：请求受理或已完成返回ESP_OK，否则返回对应错误码。
 */
esp_err_t rc_airlink_trainer_create(void);
esp_err_t rc_airlink_trainer_open(void);
esp_err_t rc_airlink_trainer_close(void);
esp_err_t rc_airlink_trainer_join(uint16_t pin);
esp_err_t rc_airlink_trainer_exit(void);

#ifdef __cplusplus
}
#endif
