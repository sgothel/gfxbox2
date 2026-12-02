/**
 * Author: Svenson Han Göthel
 * Funktion Name: Tron.cpp
 */
#include <tron.hpp>
#include <pixel/pixel4f.hpp>
#include <pixel/pixel2f.hpp>
#include <pixel/pixel2i.hpp>
#include "pixel/pixel.hpp"

#include <cstdio>
#include <cmath>

using pixel::PI;
using pixel::PI_2;

void mainloop() {
    static const pixel::f4::vec_t text_color(0.5f, 0.5f, 0.5f, 1.0f);
    static const float ax1 = pixel::cart_coord.min_x() + 50;
    static const float ax2 = pixel::cart_coord.max_x() - 50;
    static const float ay1 = 0;
    static const int text_height = 24;

    static Tron::Motorrad p1(pixel::f2::point_t(ax1, ay1), 0);
    static Tron::Motorrad p2(pixel::f2::point_t(ax2, ay1), PI);
    static uint64_t t_last = getElapsedMillisecond(); // [ms]
    static int a1 = 0;
    static int a2 = 0;
    static pixel::input_event_t event;

    bool animating = !event.paused();
    const uint64_t t1 = getElapsedMillisecond();  // [ms]
    const float dt = (float)(t1 - t_last) / 1000.0f;     // [s]
    t_last = t1;
    const pixel::f2::point_t tl_text(pixel::cart_coord.min_x(), pixel::cart_coord.max_y());
    pixel::texture_ref hud_text = pixel::make_text(tl_text, 0, text_color, text_height,
            "Tron %4d (%.2f m/s), MCP %4d (%.2f m/s), fps %5.2f, %s",
            a1, p1.velo, a2, p2.velo, pixel::gpu_avg_fps(), animating?"animating":"paused");
    while(pixel::handle_one_event(event)) {
        if( event.pressed_and_clr( pixel::input_event_type_t::WINDOW_CLOSE_REQ ) ) {
            printf("Exit Application\n");
            #if defined(__EMSCRIPTEN__)
                emscripten_cancel_main_loop();
            #else
                exit(0);
            #endif
        } else if( event.pressed_and_clr( pixel::input_event_type_t::WINDOW_RESIZED ) ) {
            // nop for this demo, resize already performed
        }
        animating = !event.paused();

        if( event.released_and_clr(pixel::input_event_type_t::RESET) ){
            p1.reset();
            p2.reset();
            a1 = 0;
            a2 = 0;
        }
        if( event.has_any_p2() ) {
            if( event.pressed_and_clr(pixel::input_event_type_t::P2_UP) && p1.velo < 3000.0f) {
                p1.changeSpeed(1.10f);
            } else if( event.pressed_and_clr(pixel::input_event_type_t::P2_DOWN) && p1.velo > 1.0f) {
                p1.changeSpeed(0.90f);
            } else if( event.pressed_and_clr(pixel::input_event_type_t::P2_LEFT) ) {
                p1.rotate(PI_2);
            } else if( event.pressed_and_clr(pixel::input_event_type_t::P2_RIGHT) ) {
                p1.rotate(-PI_2);
            }
        }
        if( event.has_any_p1() ) {
            if( event.pressed_and_clr(pixel::input_event_type_t::P1_UP) && p2.velo < 3000.0f) {
                p2.changeSpeed(1.10f);
            } else if( event.pressed_and_clr(pixel::input_event_type_t::P1_DOWN) && p2.velo > 1.0f) {
                p2.changeSpeed(0.90f);
            } else if( event.pressed_and_clr(pixel::input_event_type_t::P1_LEFT) ) {
                p2.rotate(PI_2);
            } else if( event.pressed_and_clr(pixel::input_event_type_t::P1_RIGHT) ) {
                p2.rotate(-PI_2);
            }
        }
    }
    float dbs = 2000;
    if(animating){
        if(p1.velo > 10.0f && p1.velo < dbs){
            p1.velo -= 0.01;
        } else if(p1.velo > dbs){
            p1.velo -= 1;
        }

        if(p2.velo > 10.0f && p1.velo < dbs){
            p2.velo -= 0.01;
        } else if(p2.velo > dbs){
            p2.velo -= 1;
        }

        p1.tick(dt);
        if(!p1.body.on_screen()){
            //  std::cout << "Exited P1: " << p1.toString() << std::endl;
            p1.reset();
            p2.reset();
            a2 += 100;
        }

        if(p1.velo < dbs){
            if( p1.intersects0(p2) ) {
                //     std::cout << "Crash P1: " << p1.toString() << std::endl;
                p1.reset();
                p2.reset();
                a2 += (int)p2.velo;
            }
        }
        p2.tick(dt);
        if(!p2.body.on_screen()){
            //   std::cout << "Exited P2: " << p2.toString() << std::endl;
            p2.reset();
            p1.reset();
            a1 += 100;
        }

        if(p2.velo < dbs){
            if( p2.intersects0(p1) ) {
                //  std::cout << "Crash P2: " << p2.toString() << std::endl;
                p2.reset();
                p1.reset();
                a1 += (int)p1.velo;
            }
        }
    }
    // white background
    pixel::clear_pixel_fb( 255, 255, 255, 255);

    pixel::set_pixel_color(0, 0, 255, 255);
    p1.draw();

    pixel::set_pixel_color(255, 0, 0, 255);
    p2.draw();

    pixel::swap_pixel_fb(false);
    if( nullptr != hud_text ) {
        const uint32_t dx = ( pixel::fb_width - hud_text->width*hud_text->dest_sx ) / 2;
        hud_text->draw_fbcoord((int)dx, 0);
    }
    pixel::swap_gpu_buffer();
}

int main(int argc, char *argv[])
{
    int window_width = 1920, window_height = 1000;
    #if defined(__EMSCRIPTEN__)
        window_width = 1024, window_height = 576; // 16:9
    #endif
   {
        for(int i=1; i<argc; ++i) {
            if( 0 == strcmp("-width", argv[i]) && i+1<argc) {
                window_width = atoi(argv[i+1]);
                ++i;
            } else if( 0 == strcmp("-height", argv[i]) && i+1<argc) {
                window_height = atoi(argv[i+1]);
                ++i;
            }
        }
    }
    {
        const float origin_norm[] = { 0.5f, 0.5f };
        if( !pixel::init_gfx_subsystem(argv[0], "tron", window_width, window_height, origin_norm) ) {
            return 1;
        }
    }
    log_printf(0, "XX %s\n", pixel::cart_coord.toString().c_str());
    {
        float w = pixel::cart_coord.width();
        float h = pixel::cart_coord.height();
        float r01 = h/w;
        float a = w / h;
        printf("-w %f [x]\n-h %f [y]\n-r1 %f [y/x]\n-r2 %f [x/y]\n", w, h, r01, a);
    }
    #if defined(__EMSCRIPTEN__)
        emscripten_set_main_loop(mainloop, 0, 1);
    #else
        while( true ) { mainloop(); }
    #endif
}
