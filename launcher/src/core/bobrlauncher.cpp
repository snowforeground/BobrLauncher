#include <RmlUi/Core.h>
#include <RmlUi/Debugger.h>
#include <RmlUi_Backend.h>

namespace {

bool g_exit_requested = false;

class StartClickListener final : public Rml::EventListener {
public:
  void ProcessEvent(Rml::Event &event) override {
    if (Rml::Element *target = event.GetCurrentElement()) {
      target->SetInnerRML("Started");
      target->SetProperty("background-color", "#1f6feb");
    }
  }
};

bool OnKeyDown(Rml::Context * /*context*/, Rml::Input::KeyIdentifier key,
               int /*key_modifier*/, float /*native_dp_ratio*/, bool priority) {
  if (priority) {
    if (key == Rml::Input::KI_ESCAPE) {
      g_exit_requested = true;
      return false;
    }
    if (key == Rml::Input::KI_F8) {
      Rml::Debugger::SetVisible(!Rml::Debugger::IsVisible());
      return false;
    }
  }
  return true;
}

} // namespace

int main() {
  constexpr int window_width = 1280;
  constexpr int window_height = 720;

  if (!Backend::Initialize("RmlUi App", window_width, window_height, true)) {
    return -1;
  }

  Rml::SetSystemInterface(Backend::GetSystemInterface());
  Rml::SetRenderInterface(Backend::GetRenderInterface());

  if (!Rml::Initialise()) {
    Backend::Shutdown();
    return -1;
  }

  Rml::Context *context =
      Rml::CreateContext("main", Rml::Vector2i(window_width, window_height));
  if (!context) {
    Rml::Shutdown();
    Backend::Shutdown();
    return -1;
  }

  Rml::Debugger::Initialise(context);

  if (!Rml::LoadFontFace("/usr/share/fonts/TTF/DejaVuSans.ttf")) {
    Rml::Shutdown();
    Backend::Shutdown();
    return -1;
  }

  Rml::ElementDocument *document = context->LoadDocument("ui/index.rml");
  if (!document) {
    Rml::Shutdown();
    Backend::Shutdown();
    return -1;
  }
  document->Show();

  // Must remain alive until after Rml::Shutdown()
  StartClickListener start_listener;
  if (Rml::Element *start_button = document->GetElementById("btn-start")) {
    start_button->AddEventListener(Rml::EventId::Click, &start_listener);
  }

  while (!g_exit_requested &&
         Backend::ProcessEvents(context, &OnKeyDown, true)) {
    context->Update();

    Backend::BeginFrame();
    context->Render();
    Backend::PresentFrame();
  }

  Rml::Shutdown();
  Backend::Shutdown();
  return 0;
}
