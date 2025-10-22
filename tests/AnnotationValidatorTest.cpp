#include <gtest/gtest.h>
#include "dsannotation/parsing/AnnotationValidator.h"

namespace dsannotation::parsing::tests {

class AnnotationValidatorTest : public ::testing::Test {
protected:
    AnnotationValidator validator;
    support::SourceLocationInfo testLocation{"test.cpp", 1, 1};
};

TEST_F(AnnotationValidatorTest, ValidatesBalancedBraces) {
    auto result = validator.validateComment("@component{name: \"test\"}", testLocation);
    EXPECT_FALSE(result.hasCriticalErrors());
    EXPECT_TRUE(result.errors.empty());
}

TEST_F(AnnotationValidatorTest, DetectsUnbalancedBraces) {
    auto result = validator.validateComment("@component{name: \"test\"", testLocation);
    EXPECT_TRUE(result.hasCriticalErrors());
    EXPECT_FALSE(result.errors.empty());
    EXPECT_TRUE(result.errors[0].message.find("Unclosed brace") != std::string::npos);
}

TEST_F(AnnotationValidatorTest, DetectsMismatchedBraces) {
    auto result = validator.validateComment("@component{name: \"test\"]", testLocation);
    EXPECT_TRUE(result.hasCriticalErrors());
    EXPECT_FALSE(result.errors.empty());
    EXPECT_TRUE(result.errors[0].message.find("Mismatched braces") != std::string::npos);
}

TEST_F(AnnotationValidatorTest, DetectsUnclosedQuotes) {
    auto result = validator.validateComment("@component{name: \"test}", testLocation);
    EXPECT_TRUE(result.hasCriticalErrors());
    EXPECT_FALSE(result.errors.empty());
    EXPECT_TRUE(result.errors[0].message.find("Unclosed quote") != std::string::npos);
}

TEST_F(AnnotationValidatorTest, ExtractsComponentAnnotation) {
    auto result = validator.validateComment("@component{name: \"TestComponent\"}", testLocation);
    EXPECT_FALSE(result.hasCriticalErrors());
    EXPECT_EQ(result.annotations.size(), 1);
    EXPECT_EQ(result.annotations[0].type, AnnotationType::Component);
    EXPECT_EQ(result.annotations[0].content, "name: \"TestComponent\"");
}

TEST_F(AnnotationValidatorTest, ExtractsMultipleAnnotations) {
    std::string comment = R"(@component{name: "Test"}
@properties{prop1: "value1"}
@reference{interface: "IService"})";
    
    auto result = validator.validateComment(comment, testLocation);
    EXPECT_FALSE(result.hasCriticalErrors());
    EXPECT_EQ(result.annotations.size(), 3);
    
    EXPECT_EQ(result.annotations[0].type, AnnotationType::Component);
    EXPECT_EQ(result.annotations[1].type, AnnotationType::Properties);
    EXPECT_EQ(result.annotations[2].type, AnnotationType::Reference);
}

TEST_F(AnnotationValidatorTest, ValidatesEmptyAnnotations) {
    auto result = validator.validateComment("@component", testLocation);
    EXPECT_FALSE(result.hasCriticalErrors());
    EXPECT_EQ(result.annotations.size(), 1);
    EXPECT_EQ(result.annotations[0].type, AnnotationType::Component);
    EXPECT_TRUE(result.annotations[0].content.empty());
}

TEST_F(AnnotationValidatorTest, ValidatesFilePathsForSecurity) {
    auto result = validator.validateComment("@property{\"../../../etc/passwd\"}", testLocation);
    EXPECT_FALSE(result.hasCriticalErrors()); // Should not be critical, but should warn
    EXPECT_FALSE(result.warnings.empty());
    EXPECT_TRUE(result.warnings[0].message.find("path traversal") != std::string::npos);
}

TEST_F(AnnotationValidatorTest, AllowsAnnotationsWithComponent) {
    std::string comment = R"(@component{name: "TestComponent"}
@properties{prop1: "value1"}
@reference{interface: "IService"})";
    
    auto result = validator.validateComment(comment, testLocation);
    EXPECT_FALSE(result.hasCriticalErrors());
    EXPECT_EQ(result.annotations.size(), 3);
}

TEST_F(AnnotationValidatorTest, AllowsComponentAlone) {
    std::string comment = "@component{name: \"TestComponent\"}";
    
    auto result = validator.validateComment(comment, testLocation);
    EXPECT_FALSE(result.hasCriticalErrors());
    EXPECT_EQ(result.annotations.size(), 1);
}

TEST_F(AnnotationValidatorTest, RejectsOversizedComments) {
    std::string largeComment(70000, 'x'); // Larger than MAX_COMMENT_LENGTH
    auto result = validator.validateComment(largeComment, testLocation);
    EXPECT_TRUE(result.hasCriticalErrors());
    EXPECT_FALSE(result.errors.empty());
    EXPECT_TRUE(result.errors[0].message.find("exceeds maximum length") != std::string::npos);
}

} // namespace dsannotation::parsing::tests