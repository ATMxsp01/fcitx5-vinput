#pragma once

#include <cstddef>
#include <filesystem>
#include <functional>
#include <span>
#include <string>
#include <string_view>
#include <unordered_set>

#include "common/utils/expected.h"

namespace vinput::asr {

struct TransparentStringHash {
  using is_transparent = void;

  [[nodiscard]] std::size_t operator()(std::string_view sv) const noexcept {
    return std::hash<std::string_view>{}(sv);
  }
};

struct BpeVocabIndex {
  std::unordered_set<std::string, TransparentStringHash, std::equal_to<>> pieces;
  std::size_t max_piece_bytes{0};
  bool has_byte_fallback{false};

  // Returns true if SentencePiece encoding of `word` ("▁" + word) can cover
  // the entire string using vocabulary pieces (or byte-fallback) without <unk>.
  [[nodiscard]] bool CanSegmentWord(std::string_view word) const;
};

struct SentencePieceRecord {
  std::string piece;
  float score{0.0F};
};

Expected<SentencePieceRecord> ParseSentencePiece(std::span<const std::byte> message);

Expected<BpeVocabIndex> LoadBpeVocabIndex(const std::filesystem::path& vocab_path);

} // namespace vinput::asr

// Exports the piece table embedded in a SentencePiece ModelProto to the text
// vocabulary format expected by sherpa-onnx's model.bpe_vocab option.
vinput::Expected<void> ExportSentencePieceVocabulary(const std::filesystem::path& model_path,
                                                     const std::filesystem::path& vocab_path);

// Checks the tab-separated piece/score format consumed by simple-sentencepiece.
vinput::Expected<void> ValidateBpeVocabulary(const std::filesystem::path& vocab_path);
