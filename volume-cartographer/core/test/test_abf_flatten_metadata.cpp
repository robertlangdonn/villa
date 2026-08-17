#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include "vc/core/util/QuadSurface.hpp"
#include "vc/flattening/ABFFlattening.hpp"

#include <opencv2/core.hpp>

#include <memory>

TEST_CASE("ABF flattening preserves input provenance metadata")
{
    cv::Mat_<cv::Vec3f> points(6, 6);
    for (int row = 0; row < points.rows; ++row) {
        for (int col = 0; col < points.cols; ++col) {
            points(row, col) = cv::Vec3f(
                static_cast<float>(col), static_cast<float>(row), 100.f);
        }
    }

    QuadSurface source(points, cv::Vec2f(1.f, 1.f));
    source.meta["scroll_source"] = "PHerc1203";
    source.meta["target_volume"] = "20260319130212";
    source.meta["seed"] = utils::Json::array();
    source.meta["seed"].push_back(123);
    source.meta["seed"].push_back(456);
    source.meta["seed"].push_back(789);
    source.meta["vc_gsfs_mode"] = "normal";

    vc::ABFConfig config;
    config.useABF = false;
    config.scaleToOriginalArea = false;

    std::unique_ptr<QuadSurface> flattened(
        vc::abfFlattenToNewSurface(source, config));
    REQUIRE(flattened != nullptr);
    CHECK(flattened->meta["scroll_source"].get_string() == "PHerc1203");
    CHECK(flattened->meta["target_volume"].get_string() == "20260319130212");
    CHECK(flattened->meta["seed"][0].get_int() == 123);
    CHECK(flattened->meta["vc_gsfs_mode"].get_string() == "normal");
}
