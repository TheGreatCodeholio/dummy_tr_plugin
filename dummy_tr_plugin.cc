#include "../../trunk-recorder/plugin_manager/plugin_api.h"

#include <boost/dll/alias.hpp>
#include <boost/log/trivial.hpp>
#include <random>
#include <string>
#include <vector>

class Random_Note_Plugin : public Plugin_Api {
public:
  Random_Note_Plugin() = default;

  int parse_config(json config_data) override {
    enabled_ = config_data.value("enabled", true);

    if (config_data.contains("messages") && config_data["messages"].is_array()) {
      messages_.clear();
      for (const auto &item : config_data["messages"]) {
        if (item.is_string()) {
          messages_.push_back(item.get<std::string>());
        }
      }
    }

    return 0;
  }

  int start() override {
    if (messages_.empty()) {
      messages_ = {
          "random note one",
          "random note two",
          "random note three",
          "random note four"
      };
    }
    return 0;
  }

  int call_end(Call_Data_t &call_info, nlohmann::ordered_json &plugin_ctx) override {
    if (!enabled_) {
      return 0;
    }

    if (!plugin_ctx.is_object()) {
      plugin_ctx = nlohmann::ordered_json::object();
    }

    const std::string note = pick_message();

    plugin_ctx["note"] = note;
    plugin_ctx["call_num"] = call_info.call_num;
    plugin_ctx["talkgroup"] = call_info.talkgroup;
    plugin_ctx["short_name"] = call_info.short_name;

    BOOST_LOG_TRIVIAL(info)
        << "[" << call_info.short_name << "]\t"
        << call_info.call_num << "C\t"
        << "random_note_plugin added note: " << note;

    return 0;
  }

private:
  bool enabled_ = true;
  std::vector<std::string> messages_;
  std::mt19937 rng_{std::random_device{}()};

  std::string pick_message() {
    if (messages_.empty()) {
      return "random note";
    }

    std::uniform_int_distribution<std::size_t> dist(0, messages_.size() - 1);
    return messages_[dist(rng_)];
  }
};

extern "C" boost::shared_ptr<Plugin_Api> create_plugin() {
  return boost::shared_ptr<Plugin_Api>(new Random_Note_Plugin());
}

BOOST_DLL_ALIAS(create_plugin, create_plugin)