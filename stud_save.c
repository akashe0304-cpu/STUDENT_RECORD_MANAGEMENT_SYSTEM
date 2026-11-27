#include"header.h"
void save(ST*ptr)
{
	int r,cnt=0;
	float m;
	char Name[50];
	ST*temp,*prv;
	ST*new,*head=NULL,*last=NULL;
	if(ptr==NULL){
		fprintf(stderr,"No Record....\n");
		return;
	}
	/* make a copy of the list and sort it by roll number */
	temp=ptr;
	while(temp!=NULL)
	{
		new=malloc(sizeof(ST));
		new->roll=temp->roll;
		strcpy(new->name,temp->name);
		new->mark=temp->mark;
		new->next=NULL;
		if(head==NULL)
			head=new;
		else
			last->next=new;
		last=new;
		cnt++;
		temp=temp->next;
	}
	while(cnt!=0)
	{
		temp=head;
		prv=head->next;
		while(prv!=NULL)
		{
			if((temp->roll)>(prv->roll))
			{
				m=temp->mark;
				temp->mark=prv->mark;
				prv->mark=m;

				r=temp->roll;
				temp->roll=prv->roll;
				prv->roll=r;

				strcpy(Name,temp->name);
				strcpy(temp->name,prv->name);
				strcpy(prv->name,Name);
			}
			temp=temp->next;
			prv=prv->next;
		}
		cnt--;
	}
	FILE*fs=fopen("student","w");
	fprintf(fs,"--------------------------------------------------\n");
	fprintf(fs,"Roll\t\tName\t\tMark\n");
	fprintf(fs,"--------------------------------------------------\n");
	temp=head;
	while(temp!=NULL)
	{
		fprintf(fs,"%d\t\t%s\t\t%.2f\n",temp->roll,temp->name,temp->mark);
		temp=temp->next;
	}
	fclose(fs);
	/* free the copy */
	while(head!=NULL)
	{
		temp=head;
		head=head->next;
		free(temp);
	}
	printf("successfully saved...\n");
}
