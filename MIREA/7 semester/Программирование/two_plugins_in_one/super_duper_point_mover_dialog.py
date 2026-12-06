
import os

from qgis.PyQt import uic
from qgis.PyQt import QtWidgets

FORM_CLASS, _ = uic.loadUiType(os.path.join(
    os.path.dirname(__file__), 'super_duper_point_mover_dialog_base.ui'))


class SuperDuperPointMoverDialog(QtWidgets.QDialog, FORM_CLASS):
    def __init__(self, parent=None):
        """Constructor."""
        super(SuperDuperPointMoverDialog, self).__init__(parent)
        self.setupUi(self)
