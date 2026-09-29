#include <iostream>
#include <LHAPDF/LHAPDF.h>
#include <fstream>
#include <vector>
#include <iomanip>

using namespace std;

vector<double> x_vec = {1.000000e-05, 1.202264e-05, 1.445440e-05, 1.737801e-05, 2.089296e-05, 2.511886e-05, 3.019952e-05, 3.630781e-05, 4.365158e-05, 5.248075e-05, 6.309573e-05, 7.585776e-05, 9.120108e-05, 1.096478e-04, 1.318257e-04, 1.584893e-04, 1.905461e-04, 2.290868e-04, 2.754229e-04, 3.311311e-04, 3.981072e-04, 4.786301e-04, 5.754399e-04, 6.918310e-04, 8.317638e-04, 1.000000e-03, 1.202264e-03, 1.445440e-03, 1.737801e-03, 2.089296e-03, 2.511886e-03, 3.019952e-03, 3.630781e-03, 4.365158e-03, 5.248075e-03, 6.309573e-03, 7.585776e-03, 9.120108e-03, 1.096478e-02, 1.318257e-02, 1.584893e-02, 1.905461e-02, 2.290868e-02, 2.754229e-02, 3.311311e-02, 3.981072e-02, 4.786301e-02, 5.754399e-02, 6.918310e-02, 8.317638e-02, 1.000000e-01, 1.183673e-01, 1.367347e-01, 1.551020e-01, 1.734694e-01, 1.918367e-01, 2.102041e-01, 2.285714e-01, 2.469388e-01, 2.653061e-01, 2.836735e-01, 3.020408e-01, 3.204082e-01, 3.387755e-01, 3.571429e-01, 3.755102e-01, 3.938776e-01, 4.122449e-01, 4.306122e-01, 4.489796e-01, 4.673469e-01, 4.857143e-01, 5.040816e-01, 5.224490e-01, 5.408163e-01, 5.591837e-01, 5.775510e-01, 5.959184e-01, 6.142857e-01, 6.326531e-01, 6.510204e-01, 6.693878e-01, 6.877551e-01, 7.061224e-01, 7.244898e-01, 7.428571e-01, 7.612245e-01, 7.795918e-01, 7.979592e-01, 8.163265e-01, 8.346939e-01, 8.530612e-01, 8.714286e-01, 8.897959e-01, 9.081633e-01, 9.265306e-01, 9.448980e-01, 9.632653e-01, 9.816327e-01, 1.000000e+00};

vector<double> Q_vec = {1.000000e+00, 1.124658e+00, 1.264855e+00, 1.422529e+00, 1.599859e+00, 1.799294e+00, 2.023590e+00, 2.275846e+00, 2.559548e+00, 2.878616e+00, 3.237458e+00, 3.641032e+00, 4.094915e+00, 4.605378e+00, 5.179475e+00, 5.825137e+00, 6.551286e+00, 7.367955e+00, 8.286428e+00, 9.319396e+00, 1.048113e+01, 1.178769e+01, 1.325711e+01, 1.490972e+01, 1.676833e+01, 1.885863e+01, 2.120951e+01, 2.385344e+01, 2.682696e+01, 3.017115e+01, 3.393222e+01, 3.816213e+01, 4.291934e+01, 4.826957e+01, 5.428675e+01, 6.105402e+01, 6.866488e+01, 7.722450e+01, 8.685114e+01, 9.767781e+01, 1.098541e+02, 1.235483e+02, 1.389495e+02, 1.562707e+02, 1.757511e+02, 1.976598e+02, 2.222996e+02, 2.500110e+02, 2.811769e+02, 3.162278e+02};

vector<int> id_vec = {-5,-4,-3,-2,-1, 1, 2, 3, 4, 5, 21};

int main()
{
   LHAPDF::PDF *pdf_pol;

   LHAPDF::PDF *pdf_unpol;

   ofstream pdf_plus_plus("pdf_plus_plus.dat");
   ofstream pdf_plus_minus("pdf_plus_minus.dat");
   ofstream pdf_minus_minus("pdf_minus_minus.dat");
   ofstream pdf_minus_plus("pdf_minus_plus.dat");

   cout << "work" << endl;

   pdf_plus_plus << scientific << setprecision(6);
   pdf_plus_minus << scientific << setprecision(6);
   pdf_minus_minus << scientific << setprecision(6);
   pdf_minus_plus << scientific << setprecision(6);

   pdf_plus_plus << setw(17);
   pdf_plus_minus << setw(17);
   pdf_minus_minus << setw(17);
   pdf_minus_plus << setw(17);

   pdf_pol = LHAPDF::mkPDF("NNPDFpol20_nlo_as_01180");

   pdf_unpol = LHAPDF::mkPDF("NNPDF31_nlo_as_0118");

   pdf_plus_plus << "PdfType: central" <<endl; 
   pdf_plus_plus << "Format: lhagrid1" <<endl;
   pdf_plus_plus << "---" << endl;

   pdf_plus_minus << "PdfType: central" <<endl; 
   pdf_plus_minus << "Format: lhagrid1" <<endl;
   pdf_plus_minus << "---" << endl;

   pdf_minus_plus << "PdfType: central" <<endl; 
   pdf_minus_plus << "Format: lhagrid1" <<endl;
   pdf_minus_plus << "---" << endl;

   pdf_minus_minus << "PdfType: central" <<endl; 
   pdf_minus_minus << "Format: lhagrid1" <<endl;
   pdf_minus_minus << "---" << endl;

   for (int i = 0; i < x_vec.size(); ++i)
   {
        pdf_plus_plus << x_vec [i]<<" ";
        if (i != x_vec.size() - 1) pdf_plus_plus << " ";

        pdf_plus_minus << x_vec [i]<<" ";
        if (i != x_vec.size() - 1) pdf_plus_minus << " ";

        pdf_minus_plus << x_vec [i]<<" ";
        if (i != x_vec.size() - 1) pdf_minus_plus << " ";

        pdf_minus_minus << x_vec [i]<<" ";
        if (i != x_vec.size() - 1) pdf_minus_minus << " ";
   }

   pdf_plus_plus << endl;
   pdf_plus_minus << endl;
   pdf_minus_plus << endl;
   pdf_minus_minus << endl;

   for (int i = 0; i < Q_vec.size(); ++i)
   {
        pdf_plus_plus << Q_vec [i]<<" ";
        if (i != Q_vec.size() - 1) pdf_plus_plus << " ";

        pdf_plus_minus << Q_vec [i]<<" ";
        if (i != Q_vec.size() - 1) pdf_plus_minus << " ";

        pdf_minus_plus << Q_vec [i]<<" ";
        if (i != Q_vec.size() - 1) pdf_minus_plus << " ";

        pdf_minus_minus << Q_vec [i]<<" ";
        if (i != Q_vec.size() - 1) pdf_minus_minus << " ";
   }

   pdf_plus_plus << endl;
   pdf_plus_minus << endl;
   pdf_minus_plus << endl;
   pdf_minus_minus << endl;

   pdf_plus_plus << "-5 -4 -3 -2 -1 1 2 3 4 5 21" << endl;
   pdf_plus_minus << "-5 -4 -3 -2 -1 1 2 3 4 5 21" << endl;
   pdf_minus_plus << "-5 -4 -3 -2 -1 1 2 3 4 5 21" << endl;
   pdf_minus_minus << "-5 -4 -3 -2 -1 1 2 3 4 5 21" << endl;


   pdf_plus_plus << scientific << setprecision(11);
   pdf_plus_minus << scientific << setprecision(11);
   pdf_minus_minus << scientific << setprecision(11);
   pdf_minus_plus << scientific << setprecision(11);

     for (double x:x_vec)
     {
          for (double Q:Q_vec)
          {
               int i = 0;
               for (int id :id_vec)
               {
                    pdf_plus_plus << (pdf_pol->xfxQ2(id,x,Q) + pdf_unpol->xfxQ2(id,x,Q)) * 0.5<<" ";
                    pdf_minus_minus << (pdf_pol->xfxQ2(id,x,Q) + pdf_unpol->xfxQ2(id,x,Q)) * 0.5<<" ";

                    pdf_plus_minus << -(pdf_pol->xfxQ2(id,x,Q) - pdf_unpol->xfxQ2(id,x,Q)) * 0.5<<" ";
                    pdf_minus_plus << -(pdf_pol->xfxQ2(id,x,Q) - pdf_unpol->xfxQ2(id,x,Q)) * 0.5<<" ";

                    i++;
                    //if (i != id_vec.size() - 1) pdf_plus_plus << " ";
                   // if (i != id_vec.size() - 1) pdf_plus_minus << " ";
                   // if (i != id_vec.size() - 1) pdf_minus_plus << " ";
                   // if (i != id_vec.size() - 1) pdf_minus_minus << " ";

               }
               pdf_plus_plus << endl;
               pdf_minus_minus << endl;
               pdf_minus_plus << endl;
               pdf_plus_minus << endl;
          }
     }
     pdf_plus_plus << "---";
     pdf_minus_minus << "---";
     pdf_minus_plus << "---";
     pdf_plus_minus << "---";

   return 0;
}
