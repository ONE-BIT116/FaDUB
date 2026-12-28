using System;
using System.Drawing;
using System.IO;
using System.Windows.Forms;

namespace Fadub {
    internal sealed class MapView : Panel {
        readonly Scene scene;
        internal Tile Selected;
        internal Action<Tile> Pick;
        internal Action<int,int> Place;
        internal bool Painting;
        internal bool Playing { get; set; }
        float halfWidth,halfHeight;
        internal void Fit(){
            halfWidth=scene.Iso?270:306;
            halfHeight=scene.Iso?205:198;
            foreach(var tile in scene.Tiles){
                if(scene.Iso){
                    halfWidth=Math.Max(halfWidth,Math.Abs((tile.X-tile.Y)*30f)+30);
                    halfHeight=Math.Max(halfHeight,Math.Abs((tile.X+tile.Y)*15f+24)+tile.Elevation+15);
                }else{
                    halfWidth=Math.Max(halfWidth,Math.Abs(tile.X*36f)+18);
                    halfHeight=Math.Max(halfHeight,Math.Abs(tile.Y*36f)+18);
                }
            }
            Invalidate();
        }
        public MapView(Scene data) {
            scene=data; Fit(); DoubleBuffered=true; ResizeRedraw=true; Dock=DockStyle.Fill;
            BackColor=Color.FromArgb(23,28,38);
        }
        internal float ScaleFactor { get { return Math.Min((float)Math.Max(1,Width-28)/(2*halfWidth),
            (float)Math.Max(1,Height-28)/(2*halfHeight)); } }
        internal PointF Screen(float x,float y) { return new PointF(Width/2f+x*ScaleFactor,Height/2f+y*ScaleFactor); }
        PointF[][] Faces(Tile t) {
            if (!scene.Iso) {
                int x=t.X*36-18, y=t.Y*36-18;
                return new[]{new[]{Screen(x,y),Screen(x+35,y),Screen(x+35,y+35),Screen(x,y+35)}};
            }
            int cx=(t.X-t.Y)*30, baseY=(t.X+t.Y)*15+24, cy=baseY-t.Elevation;
            var left=Screen(cx-30,cy); var front=Screen(cx,cy+15); var right=Screen(cx+30,cy);
            var bottom=Screen(cx,baseY+15);
            return new[]{new[]{left,front,bottom,Screen(cx-30,baseY)},
                new[]{front,right,Screen(cx+30,baseY),bottom},new[]{Screen(cx,cy-15),right,front,left}};
        }
        protected override void OnPaint(PaintEventArgs e) {

            if(!Playing)using(var dot=new SolidBrush(Color.FromArgb(46,58,68))){
                for(int y=Height/2%22;y<Height;y+=22)
                    for(int x=Width/2%22;x<Width;x+=22)e.Graphics.FillRectangle(dot,x,y,2,2);
            }
            foreach (var t in scene.Tiles) {
                var faces=Faces(t);
                for (int i=0;i<faces.Length;i++) {
                    double shade=faces.Length==1 || i==2 ? 1 : i==0 ? .65 : .48;
                    using (var brush=new SolidBrush(Color.FromArgb((int)(t.Tint.R*shade),(int)(t.Tint.G*shade),(int)(t.Tint.B*shade))))
                        e.Graphics.FillPolygon(brush,faces[i]);
                }
                if (t==Selected) e.Graphics.DrawPolygon(Pens.White,faces[faces.Length-1]);
            }
            base.OnPaint(e);
        }
        protected override void OnMouseDown(MouseEventArgs e) {
            base.OnMouseDown(e);
            if(Playing)return;
            if(Painting && e.Button==MouseButtons.Left){
                float x=(e.X-Width/2f)/ScaleFactor,y=(e.Y-Height/2f)/ScaleFactor;
                int tx=(int)Math.Round(scene.Iso?x/60+(y-8)/30:x/36);
                int ty=(int)Math.Round(scene.Iso?(y-8)/30-x/60:y/36);
                Place(tx,ty);
                return;
            }
            for (int i=scene.Tiles.Count-1;i>=0;i--) {
                foreach (var face in Faces(scene.Tiles[i])) {
                    using (var path=new System.Drawing.Drawing2D.GraphicsPath()) {
                        path.AddPolygon(face);
                        if (path.IsVisible(e.Location)) { Pick(scene.Tiles[i]); return; }
                    }
                }
            }
        }
    }
}


