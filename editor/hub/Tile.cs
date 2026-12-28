using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Reflection;
using System.Text;
using System.Text.RegularExpressions;

namespace Fadub {
    public class Tile {
        [ReadOnly(true)] public int X { get; set; }
        [ReadOnly(true)] public int Y { get; set; }
        [DisplayName("Цвет")] public Color Tint { get; set; }
        public override string ToString() { return string.Format("Тайл   {0}, {1}", X, Y); }
        internal virtual int Elevation { get { return 0; } }
    }
    public sealed class IslandTile : Tile {
        private int height;
        [DisplayName("Высота")]
        public int Height {
            get { return height; }
            set {
                if (value < 0 || value > 128) throw new ArgumentOutOfRangeException("Высота", "Допустимый диапазон: 0–128.");
                height = value;
            }
        }
        internal override int Elevation { get { return Height; } }
    }
}
