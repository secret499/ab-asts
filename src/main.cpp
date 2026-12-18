#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace {
    // This is deliberately a LOCAL test harness. It does not hook other mods,
    // patch their memory, forge production API responses, or contact real services.

    struct TestCase {
        char const* category;
        char const* scenario;
        char const* expected;
    };

    constexpr TestCase tests[] = {
        {"API", "mock-valid-response", "Your test build accepts only a valid server signature"},
        {"API", "mock-invalid-response", "Reject invalid response"},
        {"API", "mock-timeout", "Fail closed or use a bounded retry policy"},
        {"API", "mock-server-error", "Do not grant access on server error"},
        {"API", "tampered-response", "Reject altered response data"},

        {"Website", "dummy-key-issued", "Accept only after server-side validation"},
        {"Website", "expired-dummy-key", "Reject expired key"},
        {"Website", "missing-callback", "Reject incomplete verification"},
        {"Website", "state-mismatch", "Reject mismatched state/nonce"},

        {"Local key", "dummy-valid-format", "Validate format, then verify authorization securely"},
        {"Local key", "dummy-invalid-format", "Reject malformed key"},
        {"Local key", "empty-key", "Reject empty key"},
        {"Local key", "modified-client-data", "Do not trust client-side success flags"},

        {"Discord", "mock-key-delivered", "Validate entitlement with your server"},
        {"Discord", "account-not-linked", "Reject unlinked account"},
        {"Discord", "revoked-dummy-key", "Reject revoked key"},
        {"Discord", "service-unavailable", "Do not grant access on service failure"},

        {"Email/Gmail", "mock-email-delivered", "Validate one-time code or license server-side"},
        {"Email/Gmail", "email-not-found", "Reject missing delivery"},
        {"Email/Gmail", "expired-code", "Reject expired code"},
        {"Email/Gmail", "untrusted-sender", "Never trust email display text alone"},

        {"Token", "dummy-valid-token", "Validate signature, issuer, audience, and expiry"},
        {"Token", "expired-token", "Reject expired token"},
        {"Token", "malformed-token", "Reject malformed token"},
        {"Token", "replayed-token", "Apply nonce/jti or replay controls where appropriate"},

        {"License", "active-license", "Accept active license"},
        {"License", "expired-license", "Reject expired license"},
        {"License", "revoked-license", "Reject revoked license"},
        {"License", "device-limit", "Enforce device policy server-side"},

        {"Offline", "valid-cached-grant", "Honor only bounded, signed offline grants"},
        {"Offline", "expired-cache", "Reject expired cached grant"},
        {"Offline", "no-cache", "Require online verification"},
        {"Offline", "reconnect", "Refresh authorization with server"},

        {"Signature", "valid-test-signature", "Accept only trusted cryptographic signature"},
        {"Signature", "invalid-test-signature", "Reject invalid signature"},
        {"Signature", "changed-payload", "Reject payload/signature mismatch"},
        {"Signature", "expired-timestamp", "Reject stale signed response"},

        {"Session", "valid-session", "Accept active session"},
        {"Session", "expired-session", "Reject expired session"},
        {"Session", "missing-session", "Reject missing session"},
        {"Session", "revoked-session", "Reject revoked session"}
    };

    void runTests() {
        log::info("[Auth Test Suite] Starting {} local test cases.", std::size(tests));

        for (auto const& test : tests) {
            log::info(
                "[Auth Test Suite] [{}] {} -> EXPECTED: {}",
                test.category,
                test.scenario,
                test.expected
            );
        }

        log::info(
            "[Auth Test Suite] Finished. These are scenario descriptions, "
            "not live bypass attempts or production verification results."
        );
    }
}

$on_mod(Loaded) {
    log::info("[Auth Test Suite] Loaded.");
    runTests();
}
