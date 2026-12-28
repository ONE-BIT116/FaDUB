using System;
using System.Collections.Generic;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Windows.Forms;

namespace Fadub {
    internal static class Corners {
        internal static void Apply(Control control,int radius) {
            EventHandler resize=delegate {
                int d=Math.Min(radius*2,Math.Min(control.Width,control.Height));
                if(d<2)return;
                using(var shape=new GraphicsPath()){
                    int x=control.Width-d,y=control.Height-d;
                    shape.AddArc(0,0,d,d,180,90);shape.AddArc(x,0,d,d,270,90);
                    shape.AddArc(x,y,d,d,0,90);shape.AddArc(0,y,d,d,90,90);shape.CloseFigure();
                    var old=control.Region;control.Region=new Region(shape);if(old!=null)old.Dispose();
                }
            };
            control.Resize+=resize;resize(control,EventArgs.Empty);
        }
        internal static Panel Field(TextBox input){
            var shell=new Panel{Dock=DockStyle.Fill,BackColor=Color.FromArgb(48,59,68),Height=36,Padding=new Padding(11,7,9,5)};
            Apply(shell,9);input.BorderStyle=BorderStyle.None;input.BackColor=shell.BackColor;input.ForeColor=Color.WhiteSmoke;
            shell.Controls.Add(input);return shell;
        }
    }

    internal sealed class DependencyView : TableLayoutPanel {
        readonly Label state=new Label(), detail=new Label();
        readonly Dictionary<string,Label> badges=new Dictionary<string,Label>();
        readonly Color mint=Color.FromArgb(140,225,192), gold=Color.FromArgb(246,199,119),
            blue=Color.FromArgb(153,196,250), red=Color.FromArgb(255,154,158);
        readonly Panel summary;
        internal bool Started,Complete;
        bool gotResult;
        internal DependencyView(Button install,Button check){
            Dock=DockStyle.Fill;ColumnCount=1;RowCount=4;
            ColumnStyles.Add(new ColumnStyle(SizeType.Percent,100));
            RowStyles.Add(new RowStyle(SizeType.Absolute,62));RowStyles.Add(new RowStyle(SizeType.Absolute,102));
            RowStyles.Add(new RowStyle(SizeType.Percent,100));RowStyles.Add(new RowStyle(SizeType.Absolute,52));
            Controls.Add(new Label{Text="Зависимости",Font=new Font("Segoe UI",24,FontStyle.Bold),AutoSize=true},0,0);
            summary=new Panel{Dock=DockStyle.Fill,Padding=new Padding(20,12,16,10),Margin=new Padding(0,0,0,10)};
            Corners.Apply(summary,17);
            state.Font=new Font("Segoe UI",14,FontStyle.Bold);state.Dock=DockStyle.Top;state.Height=32;
            detail.Dock=DockStyle.Fill;detail.AutoEllipsis=true;
            summary.Controls.Add(detail);summary.Controls.Add(state);Controls.Add(summary,0,1);
            var grid=new TableLayoutPanel{Dock=DockStyle.Fill,ColumnCount=2,RowCount=2,Margin=Padding.Empty};
            for(int i=0;i<2;i++){grid.ColumnStyles.Add(new ColumnStyle(SizeType.Percent,50));grid.RowStyles.Add(new RowStyle(SizeType.Percent,50));}
            Controls.Add(grid,0,2);
            Card(grid,"gcc","C++20","Компилятор",0,0);Card(grid,"cmake","CMake","Конфигурация проекта",1,0);
            Card(grid,"ninja","Ninja","Сборка проекта",0,1);Card(grid,"sdl3","SDL3","Графика и ввод",1,1);
            var actions=new FlowLayoutPanel{Dock=DockStyle.Fill,Padding=new Padding(0,6,0,0)};
            check.BackColor=Color.FromArgb(53,66,79);actions.Controls.Add(install);actions.Controls.Add(check);Controls.Add(actions,0,3);
        }
        void Card(TableLayoutPanel grid,string key,string title,string hint,int col,int row){
            var card=new Panel{Dock=DockStyle.Fill,BackColor=Color.FromArgb(35,47,54),Padding=new Padding(16,9,10,8),Margin=new Padding(col==0?0:5,3,col==0?5:0,6)};
            Corners.Apply(card,15);grid.Controls.Add(card,col,row);
            var name=new Label{Text=title,Dock=DockStyle.Top,Font=new Font("Segoe UI",14,FontStyle.Bold),Height=27};
            var desc=new Label{Text=hint,Dock=DockStyle.Top,ForeColor=Color.Silver,Height=23};
            var badge=new Label{AutoSize=true,Padding=new Padding(8,2,8,2),BackColor=Color.FromArgb(25,34,41)};
            Corners.Apply(badge,9);badges.Add(key,badge);
            var slot=new Panel{Dock=DockStyle.Fill};slot.Controls.Add(badge);
            card.Controls.Add(slot);card.Controls.Add(desc);card.Controls.Add(name);
        }
        void Status(string title,string text,Color color){
            state.Text=title;detail.Text=text;state.ForeColor=color;
            summary.BackColor=Color.FromArgb(color.R/5+12,color.G/5+12,color.B/5+12);
            summary.AccessibleName=title+" — "+text;
        }
        void Badge(Label label,string text,Color color){label.Text=text;label.ForeColor=color;}
        internal void Begin(bool install){
            Started=true;Complete=false;gotResult=false;
            foreach(var badge in badges.Values)Badge(badge,"Проверяется",blue);
            Status(install?"Подготовка установки":"Проверяем среду","Проверка компилятора, инструментов сборки и SDL3.",blue);
        }
        internal void UpdateState(string line){
            if(!line.StartsWith("FADUB|",StringComparison.Ordinal))return;
            string[] parts=line.Split(new[]{'|'},3);if(parts.Length!=3)return;
            string key=parts[1],value=parts[2];Label badge;
            if(badges.TryGetValue(key,out badge)){
                bool present=value=="установлен";Badge(badge,present?"Установлено":"Требуется",present?mint:gold);return;
            }
            switch(key){
            case "stage": Status(value,"Настройка среды сборки проекта…",blue);break;
            case "ready":
                gotResult=Complete=true;
                foreach(var pair in badges){
                    bool optional=value=="external" && pair.Key=="ninja";
                    Badge(pair.Value,optional?"Не обязателен":"Готово",mint);
                }
                Status("Среда готова","Пробный проект C++20 с SDL3 успешно собран.",mint);break;
            case "needs":
                gotResult=true;Status(value=="0"?"Нужна проверка сборки":"Требуется настройка",value=="0"?"Пакеты установлены, но пробная сборка не удалась.":"Компонентов для установки: "+value+".",gold);break;
            case "error": gotResult=true;Status("Не удалось завершить",value,red);
                foreach(var item in badges.Values)if(item.Text=="Проверяется")Badge(item,"Не проверено",gold);
                break;
            }
        }
        internal void Finish(int code){
            if(!gotResult)UpdateState("FADUB|error|"+(code==0?"Проверка не вернула результат.":"Не удалось выполнить проверку среды.")+" Попробуйте ещё раз.");
        }
    }
}
