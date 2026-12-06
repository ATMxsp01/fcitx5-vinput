#pragma once

#include <string>
#include <string_view>
#include <vector>

struct ModelInfo;
namespace vinput::notify {
class NotificationBridge;
} // namespace vinput::notify

namespace vinput::daemon::asr {

struct TransducerHotwordOptions {
  std::string_view modeling_unit;
  std::string bpe_vocab_path;
  std::vector<std::string>* warnings = nullptr;
};

bool IsTransducerHotwordFamily(std::string_view family);
bool IsPromptHotwordFamily(std::string_view family);

// Loads one entry per line and serializes it for sherpa-onnx Transducer
// contextual biasing. The user-facing per-entry score syntax is "word:3.5";
// it is normalized to sherpa-onnx's internal "word :3.5" syntax.
bool LoadTransducerHotwords(const std::string& path, std::string* hotwords, std::string* error);

// Same as above, additionally adapting CJK words for modeling_unit="bpe" models
// whose BPE vocabulary lacks bare/multi-character CJK pieces, and collecting
// non-fatal warnings when tokens still cannot be encoded without <unk>.
bool LoadTransducerHotwords(const std::string& path, const TransducerHotwordOptions& options,
                            std::string* hotwords, std::string* error);

// Loads transducer hotwords using `info`'s modeling_unit and bpe_vocab, forwarding
// any non-fatal BPE encoding warnings to logs and `notification_bridge`.
bool LoadTransducerHotwordsForModel(const ModelInfo& info, const std::string& path,
                                    std::string_view source_id,
                                    vinput::notify::NotificationBridge* notification_bridge,
                                    std::string* hotwords, std::string* error);

// Loads one entry per line and serializes it as the comma-separated format used
// by FunASR Nano and Qwen3-ASR. A trailing per-entry score ("word:3.5") is
// removed because prompt-based models do not support per-entry scores.
bool LoadPromptHotwordsCsv(const std::string& path, std::string* hotwords, std::string* error);

// Validates the transducer tokenizer settings required by sherpa-onnx's
// EncodeHotwords(). Models advertising hotword support must declare the unit.
bool ValidateTransducerHotwordAssets(const ModelInfo& info, std::string* error);

} // namespace vinput::daemon::asr
