#include <gtest/gtest.h>
#include "AIUtil/ImageRecognizer.h"

TEST(ImageRecognizerTest, ConstructorFailsOnMissingModelOrLabel) {
    // Missing model file should throw an exception from ONNX Runtime.
    EXPECT_THROW(
        ImageRecognizer("/nonexistent-model.onnx", "/nonexistent-labels.txt"),
        std::exception);
}
