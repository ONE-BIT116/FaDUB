using System;
using System.Drawing;
using System.IO;
using System.Windows.Forms;

namespace Fadub {
    internal static class Program {
        [STAThread] static void Main(string[] args) {
            Application.EnableVisualStyles();
            Application.SetCompatibleTextRenderingDefault(false);
            try {
                if (args.Length == 1) Application.Run(new Editor(Scene.Open(args[0])));
                else Application.Run(new Hub());
            } catch (Exception ex) { MessageBox.Show(ex.Message,"Fadub Hub"); }
        }
    }
    internal class StudioForm : Form {
        internal static readonly Color PanelColor = Color.FromArgb(35,42,52);
        internal static readonly Color Accent = Color.FromArgb(51,124,103);
        protected StudioForm() {
            Font=new Font("Segoe UI",10); BackColor=PanelColor; ForeColor=Color.WhiteSmoke;
            StartPosition=FormStartPosition.CenterScreen;
        }
        protected Button ActionButton(string caption, EventHandler action) {
            var b=new Button {Text=caption,FlatStyle=FlatStyle.Flat,BackColor=Accent,ForeColor=Color.White,AutoSize=true};
            Corners.Apply(b,9); b.Padding=new Padding(5,2,5,2); b.Cursor=Cursors.Hand; b.FlatAppearance.BorderSize=0; b.Click+=action; return b;
        }
        protected void Report(Exception ex) { MessageBox.Show(this,ex.Message,Text,MessageBoxButtons.OK,MessageBoxIcon.Warning); }
    }
    internal sealed class TemplateCard : RadioButton {
        readonly SceneKind kind;
        readonly Font titleFont;
        public TemplateCard(SceneKind mode) {
            kind=mode; Text=kind==SceneKind.Island?"2.5D · Остров":kind==SceneKind.Side?"2D · Вид сбоку":"2D · Вид сверху"; AccessibleName=Text;
            Dock=DockStyle.Fill; Appearance=Appearance.Button; Cursor=Cursors.Hand;
            AutoSize=false; DoubleBuffered=true; titleFont=new Font("Segoe UI",13,FontStyle.Bold);
            Corners.Apply(this,14);
        }
        protected override void Dispose(bool disposing) {
            if(disposing)titleFont.Dispose();base.Dispose(disposing);
        }
        protected override void OnPaint(PaintEventArgs e) {
            var g=e.Graphics;
            g.Clear(Checked?Color.FromArgb(34,75,68):Color.FromArgb(39,48,59));
            g.SmoothingMode=System.Drawing.Drawing2D.SmoothingMode.AntiAlias;
            int cx=Width/2, cy=38;
            for(int y=0;y<5;y++) for(int x=0;x<5;x++){
                if(kind==SceneKind.Island){
                    int dx=cx+(x-y)*10,dy=cy+(x+y-4)*5;
                    int h=(x>0 && x<4 && y>0 && y<4)?13:5;
                    Point left=new Point(dx-10,dy-h),right=new Point(dx+10,dy-h),front=new Point(dx,dy+5-h);
                    g.FillPolygon(Brushes.DarkSlateGray,new[]{left,front,new Point(dx,dy+5),new Point(dx-10,dy)});
                    g.FillPolygon(Brushes.SeaGreen,new[]{front,right,new Point(dx+10,dy),new Point(dx,dy+5)});
                    g.FillPolygon(h==13?Brushes.MediumAquamarine:Brushes.DarkSeaGreen,new[]{left,new Point(dx,dy-5-h),right,front});
                }else if(kind==SceneKind.Side){
                    if(y==4 || (y==3 && x<2) || (y==1 && x>=3))
                        g.FillRectangle(y==4?Brushes.Sienna:y==1?Brushes.BurlyWood:Brushes.DarkSeaGreen,cx-37+x*15,cy-24+y*10,14,9);
                }else{
                    var brush=x==2?(y==2?Brushes.BurlyWood:Brushes.CadetBlue):((x+y)%2==0?Brushes.DarkSeaGreen:Brushes.MediumSeaGreen);
                    g.FillRectangle(brush,cx-37+x*15,cy-24+y*10,14,9);
                }
            }
            int mark=Width-29;
            g.DrawEllipse(Checked?Pens.Aquamarine:Pens.SlateGray,mark,12,15,15);
            if(Checked)g.FillEllipse(Brushes.Aquamarine,mark+4,16,8,8);
            TextRenderer.DrawText(g,Text,titleFont,new Rectangle(12,Height-40,Width-24,33),Color.WhiteSmoke,
                TextFormatFlags.HorizontalCenter|TextFormatFlags.VerticalCenter|TextFormatFlags.NoPadding);
            if(Focused && ShowFocusCues)ControlPaint.DrawFocusRectangle(g,new Rectangle(7,7,Width-14,Height-14),Color.White,BackColor);
        }
    }

    internal sealed class CreateProject : StudioForm {
        readonly TextBox name=new TextBox {Text="Моя игра",Dock=DockStyle.Fill,AccessibleName="Название проекта"};
        readonly TextBox parent=new TextBox {Text=Environment.GetFolderPath(Environment.SpecialFolder.MyDocuments),Dock=DockStyle.Fill,AccessibleName="Папка для проектов"};
        readonly TemplateCard iso=new TemplateCard(SceneKind.Island);
        readonly TemplateCard side=new TemplateCard(SceneKind.Side);
        internal Scene Result;
        static Label Caption(string text) {return new Label{Text=text,AutoSize=true,ForeColor=Color.Gainsboro,Anchor=AnchorStyles.Left};}
        public CreateProject() {
            Text="Новый проект";ClientSize=new Size(708,482);FormBorderStyle=FormBorderStyle.FixedDialog;MaximizeBox=false;
            BackColor=Color.FromArgb(21,28,34);StartPosition=FormStartPosition.CenterParent;
            var grid=new TableLayoutPanel{Dock=DockStyle.Fill,Padding=new Padding(26,16,26,18),ColumnCount=2,RowCount=8};
            grid.ColumnStyles.Add(new ColumnStyle(SizeType.Percent,100));grid.ColumnStyles.Add(new ColumnStyle(SizeType.AutoSize));
            foreach(int height in new[]{55,25,42,30,42,36,142})grid.RowStyles.Add(new RowStyle(SizeType.Absolute,height));
            grid.RowStyles.Add(new RowStyle(SizeType.Percent,100));Controls.Add(grid);
            var heading=Caption(Text);heading.ForeColor=Color.WhiteSmoke;heading.Font=new Font(Font.FontFamily,23,FontStyle.Bold);
            grid.Controls.Add(heading,0,0);grid.SetColumnSpan(heading,2);
            grid.Controls.Add(Caption(name.AccessibleName),0,1);
            var field=Corners.Field(name);grid.Controls.Add(field,0,2);grid.SetColumnSpan(field,2);
            grid.Controls.Add(Caption(parent.AccessibleName),0,3);grid.Controls.Add(Corners.Field(parent),0,4);
            var browse=ActionButton("Обзор…",delegate {
                using(var d=new FolderBrowserDialog{Description=parent.AccessibleName,SelectedPath=parent.Text})
                    if(d.ShowDialog(this)==DialogResult.OK)parent.Text=d.SelectedPath;
            });browse.Dock=DockStyle.Fill;browse.BackColor=PanelColor;grid.Controls.Add(browse,1,4);
            grid.Controls.Add(Caption("Шаблон сцены"),0,5);
            var modes=new TableLayoutPanel{Dock=DockStyle.Fill,Margin=Padding.Empty,ColumnCount=3,RowCount=1};
            for(int i=0;i<3;i++)modes.ColumnStyles.Add(new ColumnStyle(SizeType.Percent,1));
            var flat=new TemplateCard(SceneKind.TopDown){Checked=true,Margin=new Padding(3,3,6,9)};
            iso.Margin=new Padding(6,3,3,9);modes.Controls.Add(flat,0,0);side.Margin=new Padding(5,3,5,9);modes.Controls.Add(side,1,0);modes.Controls.Add(iso,2,0);
            grid.Controls.Add(modes,0,6);grid.SetColumnSpan(modes,2);
            var actions=new FlowLayoutPanel{AutoSize=true,WrapContents=false,Anchor=AnchorStyles.Right|AnchorStyles.Bottom};
            var cancel=ActionButton("Отмена",delegate{DialogResult=DialogResult.Cancel;});cancel.BackColor=PanelColor;
            var create=ActionButton("Создать и открыть",delegate{
                try {Result=Scene.Create(parent.Text,name.Text,iso.Checked?SceneKind.Island:side.Checked?SceneKind.Side:SceneKind.TopDown);DialogResult=DialogResult.OK;}catch(Exception ex){Report(ex);}
            });
            actions.Controls.Add(cancel);actions.Controls.Add(create);grid.Controls.Add(actions,0,7);grid.SetColumnSpan(actions,2);
            AcceptButton=create;CancelButton=cancel;ActiveControl=name;
        }
    }
}