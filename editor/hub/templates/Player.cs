using System.Drawing;
using System.Windows.Forms;

namespace Fadub {
    partial class Game {
        // Координаты в пикселях относительно центра сцены.
        float x, y;
        void Update(float seconds) {
            float step = 160 * seconds;
            if (Down(Keys.A) || Down(Keys.Left)) x -= step;
            if (Down(Keys.D) || Down(Keys.Right)) x += step;
            if (Down(Keys.W) || Down(Keys.Up)) y -= step;
            if (Down(Keys.S) || Down(Keys.Down)) y += step;
        }
        void Draw(Graphics graphics) {
            var pos = map.Screen(x,y);
            float size = 22 * map.ScaleFactor;
            graphics.FillEllipse(Brushes.Gold,pos.X-size/2,pos.Y-size/2,size,size);
        }
    }
}
