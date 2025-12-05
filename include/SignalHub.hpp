#pragma once

#include <glibmm/dispatcher.h>
#include <sigc++/sigc++.h>

// Use Glib::Dispatcher for thread-safe signal emission

class SignalHub {
public:
    using MessageSignal = sigc::signal<void(std::string)>;
    using DataSignal = sigc::signal<void(int)>;

    // Accessors for the signals (allows subscription)
    MessageSignal& on_log_message() { return m_log_message; }
    DataSignal& on_process_completed() { return m_process_completed; }
    MessageSignal& on_gui_command() { return m_gui_command; }

    // Helper emit methods (optional, but keeps code clean)
    void emit_log(const std::string& msg) { m_log_message.emit(msg); }
    void emit_process_complete(int status) { m_process_completed.emit(status); }
    void emit_command(const std::string& cmd) { m_gui_command.emit(cmd); }

private:
    MessageSignal m_log_message;
    DataSignal m_process_completed;
    MessageSignal m_gui_command;
};