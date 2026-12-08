#include <doctest.h>

#include "Fs/PhysicalFs.h"
#include "Scene/SceneNode.h"
#include "WPSceneScript.hpp"
#include "WPSceneText.hpp"
#include "WPShaderParser.hpp"
#include "WPTexImageParser.hpp"

#include <algorithm>
#include <limits>
#include <nlohmann/json.hpp>

using namespace wallpaper;

TEST_CASE("scene clock point sizes preserve authored dimensions beyond the atlas raster limit") {
    fs::VFS vfs;
    REQUIRE(vfs.Mount("/assets", fs::CreatePhysicalFs(WEKDE_TEST_DATA_DIR)));
    WPShaderParser::InitGlslang();
    struct GlslangScope {
        ~GlslangScope() { WPShaderParser::FinalGlslang(); }
    } glslangScope;

    WPTexImageParser             textures(&vfs);
    std::shared_ptr<SceneShader> shader;
    for (const float points : { 12.0f, 32.0f, 64.0f }) {
        CAPTURE(points);
        SceneNode  node;
        const auto update =
            AddSceneText(node,
                         { { "font", "scene-text-test.ttf" }, { "pointsize", points } },
                         WPTextScript { WPClockFormat {} },
                         vfs,
                         textures,
                         shader);
        REQUIRE(update);
        REQUIRE(node.Mesh());
        const auto& vertices = node.Mesh()->GetVertexArray(0);
        REQUIRE(vertices.VertexCount() == 20); // Five glyphs in HH:MM.
        float left = std::numeric_limits<float>::max(), right = -left;
        for (usize i = 0; i < vertices.DataSize(); i += vertices.OneSize()) {
            left  = std::min(left, vertices.Data()[i]);
            right = std::max(right, vertices.Data()[i]);
        }
        // The fixture has five 600/1000-em glyphs. Authored 32-point text
        // must span 400 scene units, including when its atlas is capped at 128px.
        CHECK(right - left == doctest::Approx(points * 12.5f).epsilon(0.01));
    }
}
