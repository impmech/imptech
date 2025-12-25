#include <glm/gtx/string_cast.hpp>

#include "App.hpp"
#include "TextureRenderer.hpp"
#include "Font.hpp"
#include "Mesh.hpp"
#include "MeshRendererVertexLighting.hpp"
#include "MeshRendererAnalytic.hpp"
#include "Transform.hpp"
#include "Player.hpp"

#include <glm/gtx/string_cast.hpp>

namespace impt {

    class MyApp: public App {
        TextureRenderer texture_renderer;
        Transform2D transform_2d;

        Texture stone;

        MeshRendererVertexLighting mesh_renderer;
        MeshRendererAnalytic mesh_renderer_analytic;

        Transform3D transform_3d;
        Mesh mesh;

        Font font;

        Player player;

        void begin() override {
            texture_renderer.init();
            mesh_renderer.init();
            mesh_renderer_analytic.init();

            mesh = Mesh(MeshData::ellipsoid(vec3(0, 5, 0), vec3(1, 1, 1), 32));

            stone = Image("assets/rock_texture.png").to_texture();

            font.make("assets/noto_12_24.png", 12, 24);

            player.camera.set_aspect_ratio(get_size());
        }

        void update() override {
            cursor_off();

            if (get_key(GLFW_KEY_W).pressed) player.move_forward();
            if (get_key(GLFW_KEY_S).pressed) player.move_backward();
            if (get_key(GLFW_KEY_A).pressed) player.move_left();
            if (get_key(GLFW_KEY_D).pressed) player.move_right();
            if (get_key(GLFW_KEY_SPACE).pressed) player.move_up();
            if (get_key(GLFW_KEY_LEFT_SHIFT).pressed) player.move_down();
            if (get_key(GLFW_KEY_UP).pressed) player.turn_up();
            if (get_key(GLFW_KEY_DOWN).pressed) player.turn_down();
            if (get_key(GLFW_KEY_LEFT).pressed) player.turn_left();
            if (get_key(GLFW_KEY_RIGHT).pressed) player.turn_right();
            if (get_key(GLFW_KEY_Q).pressed) player.roll_left();
            if (get_key(GLFW_KEY_E).pressed) player.roll_right();
            player.input_look = get_mouse_delta() * get_delta_time();

            player.update(get_delta_time());

            mesh_renderer_analytic.start(player.camera.to_matrix());
            mesh_renderer.draw(mesh);
            mesh_renderer.stop();

            texture_renderer.start(get_size());
            texture_renderer.stop();

            if (get_key(GLFW_KEY_ESCAPE).press) quit();
        }

        void end() override {}
    };

}

int main(int argc, char** argv) {
    impt::MyApp app;
    app.run(1024 + 512, 1024, "Demo", glm::vec3(0.0f, 0.1f, 0.2f));

    return 0;
}