#ifndef AZIMUTE_UNIT_SERVICOPRESENCA_H
#define AZIMUTE_UNIT_SERVICOPRESENCA_H

void unit_ServicoPresenca_listMembers(void);
void unit_ServicoPresenca_listMembers_interface(void);
void unit_ServicoPresenca_listMembersInto(void);
void unit_ServicoPresenca_record(void);
void unit_ServicoPresenca_record_interface(void);
void unit_ServicoPresenca_record_lista(void);
void unit_ServicoPresenca_record_listaInterface(void);
void unit_ServicoPresenca_recordList(void);
void unit_ServicoPresenca_recordingTime(void);
void unit_ServicoPresenca_query_historico(void);
void unit_ServicoPresenca_query_historicoInterface(void);
void unit_ServicoPresenca_collect(void);
void unit_ServicoPresenca_attendancePercentage(void);
void unit_ServicoPresenca_attendancePercentage_interface(void);
void unit_ServicoPresenca_generatePendingAlerts(void);
void unit_ServicoPresenca_query_alerta(void);
void unit_ServicoPresenca_query_alertaInterface(void);
void unit_ServicoPresenca_collectAlerts(void);
void unit_ServicoPresenca_canManage(void);
void unit_ServicoPresenca_contains(void);
void unit_ServicoPresenca_isRecorded(void);
void unit_ServicoPresenca_alertExists(void);

void run_unit_test_ServicoPresenca(void);

#endif
