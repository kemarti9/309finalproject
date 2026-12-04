// src/policy/policies.cpp — YOU IMPLEMENT. Spec §5.2.

#include "policy/policies.h"

#include <utility>

AllowlistPolicy::AllowlistPolicy(const std::vector<std::string>& programs)
    : programs_(programs.begin(),programs.end()){
    // done: copy the names into programs_ (an std::unordered_set).
    // Clue: sets use insert(x), not push_back(x). One-liner: in the member
    // initializer list,  programs_(programs.begin(), programs.end()).
    //(void)programs;
}

Decision AllowlistPolicy::evaluate(const CommandRequest& req) {
    if (programs_.count(req.program) > 0)
        return Decision::allow("'"+req.program+"'is on the allow list", name());
    return Decision::deny("'"+req.program+"'is not on the allow list", name());
    // done
    // Clue: test membership with  programs_.count(x) > 0  or
    // programs_.find(x) != programs_.end().  (contains() is C++20; this
    // project is C++17.)  Build results with Decision::allow(reason, name())
    // and Decision::deny(reason, name()). Any non-empty reason is fine;
    // naming the program ("'rm' is not on the allowlist") helps the user.
    //(void)req;
    //return Decision::deny("not implemented", name());
}

ArgumentPatternPolicy::ArgumentPatternPolicy(std::vector<std::string> patterns)
    : patterns_(std::move(patterns)) {}

Decision ArgumentPatternPolicy::evaluate(const CommandRequest& req) {
    std::string line = req.command_line();
    for (const std::string& pat:patterns_) {
       if (pat.empty()) {
        continue;
       }
    if (line.find(pat) != std::string::npos) {
        return Decision::deny("command has forbidden pattern\""+pat+"\"", name());
    }
    }
    return Decision::allow("no forbidden pattern in command", name());

    
    // done: search req.command_line() for each pattern.
    // Clue: std::string::find returns std::string::npos when it finds
    // nothing, NOT 0 or false. "if (line.find(p))" is true for almost
    // everything. Compare with npos.
    // Clue: skip empty patterns: every string "contains" the empty string.
    //(void)req;
    return Decision::deny("not implemented", name());
}

ConfirmPolicy::ConfirmPolicy(const std::vector<std::string>& programs) 
    : programs_(programs.begin(), programs.end()) {
    // done
    //(void)programs;
}

Decision ConfirmPolicy::evaluate(const CommandRequest& req) {
    if (programs_.count(req.program) > 0) {
        return Decision::ask("'" + req.program + "' needs confirmation", name());
    }
    // done: Decision::ask(...) for listed programs, Decision::allow(...) otherwise.
    //(void)req;
    return Decision::allow("'" + req.program +"' does not need confirmation", name());
}

RateLimitPolicy::RateLimitPolicy(std::size_t max_commands, double window_seconds, const Clock& clock)
    : max_(max_commands), window_(window_seconds), clock_(clock) {}

Decision RateLimitPolicy::evaluate(const CommandRequest& req) {
    (void)req;
    double now = clock_.now_seconds();
    while (!times_.empty() && now - times_.front() >= window_) times_.pop();
    if (times_.size() >= max_) {
        return Decision::deny("too many commands", name());
    }
    times_.push(now);
    return Decision::allow("within the rate limit", name());
    // done: drop timestamps that left the window, then decide.
    // Clues, in order:
    //  1. now = clock_.now_seconds().
    //  2. While the queue is NOT empty and its front timestamp has left the
    //     window, pop it. A timestamp s is still INSIDE when now - s < window_,
    //     so it has left when now - s >= window_ (exactly window_ seconds old
    //     counts as gone). Calling front() on an empty queue is undefined
    //     behavior (UBSan says "misaligned address"): check empty() first.
    //  3. If the queue already holds max_ timestamps: Deny, and do NOT push.
    //  4. Otherwise push(now) and Allow. Only allowed requests are recorded.
    /* (void)req;
    double now = clock_.now_seconds();
    while (!times_.empty() && now - times_.front() >= window_) times_.pop();
    if (times_.size() >= max_) {
        return Decision::deny("rate limit: too many commands in the window", name());
    }
    times_.push(now);
    //(void)max_;
    //(void)window_;
    //(void)clock_;
    return Decision::deny("not implemented", name()); */
}

std::size_t RateLimitPolicy::tracked() const noexcept { return times_.size(); }
