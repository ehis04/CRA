#include "shiftnote_msg.h"
#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

void test_format_heartbeat_topic_succeeds(void) {
    char buf[64];
    int n = shiftnote_format_heartbeat_topic(buf, sizeof(buf), "shiftnote-001");
    TEST_ASSERT_GREATER_THAN(0, n);
    TEST_ASSERT_EQUAL_STRING("shiftnote/v1/devices/shiftnote-001/heartbeat", buf);
}

void test_format_heartbeat_topic_rejects_truncation_and_empty(void) {
    char small[16];
    TEST_ASSERT_EQUAL_INT(-1, shiftnote_format_heartbeat_topic(small, sizeof(small), "shiftnote-001"));
    TEST_ASSERT_EQUAL_INT(-1, shiftnote_format_heartbeat_topic(small, sizeof(small), ""));
    TEST_ASSERT_EQUAL_INT(-1, shiftnote_format_heartbeat_topic(NULL, 16, "shiftnote-001"));
}

void test_format_heartbeat_payload_contains_expected_json(void) {
    char buf[256];
    int n = shiftnote_format_heartbeat_payload(
        buf, sizeof(buf), "shiftnote-001", "0.1.0", "abc123def456", 30000U, -55);
    TEST_ASSERT_GREATER_THAN(0, n);
    TEST_ASSERT_EQUAL_STRING(
        "{\"schema_version\":1,\"type\":\"heartbeat\",\"device_id\":\"shiftnote-001\","
        "\"firmware_version\":\"0.1.0\",\"build_id\":\"abc123def456\","
        "\"uptime_ms\":30000,\"wifi_rssi_dbm\":-55}",
        buf);
}

void test_format_heartbeat_payload_rejects_small_buffer(void) {
    char small[32];
    int n = shiftnote_format_heartbeat_payload(
        small, sizeof(small), "shiftnote-001", "0.1.0", "abc123def456", 30000U, -55);
    TEST_ASSERT_EQUAL_INT(-1, n);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_format_heartbeat_topic_succeeds);
    RUN_TEST(test_format_heartbeat_topic_rejects_truncation_and_empty);
    RUN_TEST(test_format_heartbeat_payload_contains_expected_json);
    RUN_TEST(test_format_heartbeat_payload_rejects_small_buffer);
    return UNITY_END();
}
