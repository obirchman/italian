#include "game.h"

#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_opengl3.h"

#include <SDL.h>
#if defined(IMGUI_IMPL_OPENGL_ES2)
#include <SDL_opengles2.h>
#else
#include <SDL_opengl.h>
#endif

#include <cstdio>
#include <string>

// ---- colour helpers --------------------------------------------------------
static ImVec4 col_correct  = {0.20f, 0.75f, 0.35f, 1.0f};
static ImVec4 col_wrong    = {0.85f, 0.25f, 0.25f, 1.0f};
static ImVec4 col_neutral  = {0.26f, 0.59f, 0.98f, 1.0f};
static ImVec4 col_disabled = {0.45f, 0.45f, 0.45f, 1.0f};

// ---- render the quiz window ------------------------------------------------
static void render_quiz(GameState& gs) {
    ImGuiIO& io = ImGui::GetIO();

    ImGui::SetNextWindowPos({0, 0});
    ImGui::SetNextWindowSize(io.DisplaySize);
    ImGui::Begin("Italian Practice", nullptr,
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus);

    // ---- header bar --------------------------------------------------------
    ImGui::PushFont(ImGui::GetIO().Fonts->Fonts[0]);
    ImGui::TextColored({1.0f, 0.84f, 0.0f, 1.0f}, "  Italiano  ");
    ImGui::SameLine(0, 20);
    ImGui::Text("Score: %d / %d", gs.score, gs.total);
    ImGui::SameLine(0, 20);
    ImGui::Text("Streak: %d  (best %d)", gs.streak, gs.best_streak);
    ImGui::SameLine(0, 20);

    // Category filter
    const char* cat_labels[] = {
        "All", "Greetings", "Numbers", "Colors",
        "Food", "Animals", "Travel", "Family", "Time"
    };
    int current_cat = gs.filter ? (int)*gs.filter + 1 : 0;
    ImGui::SetNextItemWidth(140);
    if (ImGui::Combo("Category", &current_cat, cat_labels, 9)) {
        gs.filter = current_cat == 0
            ? std::optional<Category>{}
            : std::optional<Category>{(Category)(current_cat - 1)};
        gs.rebuild_deck();
    }
    ImGui::PopFont();
    ImGui::Separator();

    // ---- finished screen ---------------------------------------------------
    if (gs.is_finished()) {
        ImGui::Spacing();
        ImGui::Spacing();
        float pct = gs.total > 0 ? 100.f * gs.score / gs.total : 0.f;
        ImGui::SetCursorPosX((io.DisplaySize.x - 300) * 0.5f);
        ImGui::BeginChild("results", {300, 200}, true);
        ImGui::TextColored({1.0f, 0.84f, 0.0f, 1.0f}, "   Round complete!");
        ImGui::Spacing();
        ImGui::Text("Final score : %d / %d  (%.0f%%)", gs.score, gs.total, pct);
        ImGui::Text("Best streak : %d", gs.best_streak);
        ImGui::Spacing();
        if (ImGui::Button("Play again", {280, 40}))
            gs.rebuild_deck();
        ImGui::EndChild();
        ImGui::End();
        return;
    }

    // ---- progress bar ------------------------------------------------------
    float progress = (float)gs.deck_index / (float)gs.deck.size();
    char prog_label[32];
    std::snprintf(prog_label, sizeof(prog_label),
        "%d / %d", gs.deck_index + 1, (int)gs.deck.size());
    ImGui::ProgressBar(progress, {-1, 6}, "");
    ImGui::Spacing();

    // ---- Italian word prompt -----------------------------------------------
    const auto& word = gs.current_word();
    std::string category_str = std::string("[") + category_name(word.category) + "]";

    float window_w = io.DisplaySize.x;
    ImGui::SetCursorPosX((window_w - ImGui::CalcTextSize(category_str.c_str()).x) * 0.5f);
    ImGui::TextDisabled("%s", category_str.c_str());
    ImGui::Spacing();

    ImGui::SetWindowFontScale(2.2f);
    float label_w = ImGui::CalcTextSize(word.italian.c_str()).x;
    ImGui::SetCursorPosX((window_w - label_w) * 0.5f);
    ImGui::Text("%s", word.italian.c_str());
    ImGui::SetWindowFontScale(1.0f);
    ImGui::Spacing();

    ImGui::SetCursorPosX((window_w - ImGui::CalcTextSize("What does this mean in English?").x) * 0.5f);
    ImGui::TextDisabled("What does this mean in English?");
    ImGui::Spacing();
    ImGui::Spacing();

    // ---- answer buttons ----------------------------------------------------
    constexpr float BTN_W = 300.f;
    constexpr float BTN_H = 52.f;
    constexpr float BTN_GAP = 12.f;
    float start_x = (window_w - BTN_W) * 0.5f;

    for (int i = 0; i < (int)gs.choices.size(); ++i) {
        const auto& ch = gs.choices[i];
        ImGui::SetCursorPosX(start_x);

        bool answered = gs.answer_state != AnswerState::Pending;
        ImVec4 btn_col = col_neutral;

        if (answered) {
            if (ch.correct)
                btn_col = col_correct;
            else if (i == gs.chosen_index)
                btn_col = col_wrong;
            else
                btn_col = col_disabled;
        }

        ImGui::PushStyleColor(ImGuiCol_Button,        btn_col);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered,
            answered ? btn_col : ImVec4{0.36f, 0.69f, 1.0f, 1.0f});
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  btn_col);

        bool clicked = ImGui::Button(ch.text.c_str(), {BTN_W, BTN_H});
        if (clicked && !answered)
            gs.select(i);

        ImGui::PopStyleColor(3);
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + BTN_GAP);
    }

    // ---- feedback & next ---------------------------------------------------
    if (gs.answer_state != AnswerState::Pending) {
        ImGui::Spacing();
        ImGui::SetCursorPosX(start_x);

        if (gs.answer_state == AnswerState::Correct) {
            ImGui::TextColored(col_correct, "Correct!  +1");
        } else {
            std::string msg = "Wrong. It's: " + gs.current_word().english;
            ImGui::TextColored(col_wrong, "%s", msg.c_str());
        }

        ImGui::Spacing();
        ImGui::SetCursorPosX(start_x);
        if (ImGui::Button("Next  ->", {BTN_W, 40}))
            gs.advance();
    }

    ImGui::End();
}

// ---- SDL2 + OpenGL3 application entry point --------------------------------
int main(int, char**) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        std::fprintf(stderr, "SDL_Init error: %s\n", SDL_GetError());
        return 1;
    }

    const char* glsl_version = "#version 130";
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);

    SDL_Window* window = SDL_CreateWindow(
        "Italiano - Vocabulary Practice",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        900, 640,
        SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!window) {
        std::fprintf(stderr, "SDL_CreateWindow error: %s\n", SDL_GetError());
        return 1;
    }

    SDL_GLContext gl_context = SDL_GL_CreateContext(window);
    SDL_GL_MakeCurrent(window, gl_context);
    SDL_GL_SetSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.IniFilename = nullptr; // don't persist layout to disk

    ImGui::StyleColorsDark();
    ImGui_ImplSDL2_InitForOpenGL(window, gl_context);
    ImGui_ImplOpenGL3_Init(glsl_version);

    GameState gs;
    bool running = true;

    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL2_ProcessEvent(&event);
            if (event.type == SDL_QUIT) running = false;
            if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)
                running = false;
        }

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();

        render_quiz(gs);

        ImGui::Render();
        glViewport(0, 0, (int)io.DisplaySize.x, (int)io.DisplaySize.y);
        glClearColor(0.10f, 0.10f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        SDL_GL_SwapWindow(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();
    SDL_GL_DeleteContext(gl_context);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
