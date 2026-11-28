#include "NKWindow/NKMain.h"
#include "NKWindow/NKWindow.h"
#include "NKCanvas/App/NkCanvasApp.h"
#include "NKCanvas/Renderer/Resources/NkSprite.h"

using namespace nkentseu::renderer;

class DrawableShape : public NkDrawable{
    public: 
    DrawableShape() = default;
    ~DrawableShape() override = default;
    void Draw(NkRenderTarget &target, const NkRenderStates &states) const override{

        NkVertex vertices[4];

        vertices[0] = {-50.0f, -50.0f, 0.0f, 0.0f, 255, 0, 0, 255};
        vertices[1] = {50.0f, 50.0f, 0.0f, 0.0f, 0, 255, 0, 255};
        vertices[2] = {-50.0f, 50.0f, 0.0f, 0.0f, 255, 255, 0, 255};
        vertices[3] = {50.0f, -50.0f, 0.0f, 0.0f, 255, 0, 255, 255};

        target.Draw(vertices, 4, NkPrimitiveType::NK_LINES, states);
    }
};

class MK_russelle : public NkCanvasApp{

    private:
    DrawableShape m_Shape;

    public:
     MK_russelle(){
        Config().title = "fenetre_nue" ;
        Config().width = 800;
        Config().height = 600;
        Config().clearColor=nkentseu::renderer::NkColor2D(100, 200, 25, 0);
    }
    bool OnInit () override{
        return 1;
    }
    void OnRender(NkRenderWindow &target){
        target.Clear({46, 46 ,46, 255});
    }
};
int nkmain(const nkentseu::NkEntryState &state){
    return NkCanvasApp::Run<MK_russelle>(state);
}